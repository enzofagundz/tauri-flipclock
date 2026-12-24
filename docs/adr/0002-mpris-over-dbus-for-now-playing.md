# Use MPRIS over D-Bus for now playing

The now playing card only exists in fullscreen, and only for media played by a browser. It is read through MPRIS 2 on the D-Bus session bus, by calling libdbus from a dedicated thread: a small C shim over FFI in the Blood version, the `dbus` crate's blocking API in the Rust one. There is no async runtime and no subprocess. A pure state machine (`flipclock.domain`, or `flipclock-core`) consumes player events and produces the display model, so allowlist filtering, player selection, metadata normalization and progress visibility are testable without a bus.

Only bus names under `org.mpris.MediaPlayer2.<token>` with a token in `firefox`, `chromium`, `chrome`, `zen` or `brave` count as browsers. Everything else — Rhythmbox, Spotify, mpv, `playerctld` — is ignored even when it is the only player running. A playing player wins over a paused one; when nothing plays, the most recently active allowlisted player stays on screen so a paused track does not vanish. The same allowlist validates every IPC command, so the webview cannot address an arbitrary bus name.

Chrome and Brave report an advancing `Position` and `mpris:length`, so they get the progress row. Firefox and Zen report neither; the row is omitted rather than shown stuck at zero, and no total is invented for live streams. Positions are polled once per second while the selected player is playing. The Blood version re-reads every browser player on that poll and runs it while any of them is playing, which is the same condition because a playing player is always the selected one. Durations and positions are converted from MPRIS microseconds once, in the core.

Cover art stays split between two sources. A `file:` path captured in the metadata snapshot is read by the app (in the Blood version, off the interface thread, by the same loader as remote covers), with the type sniffed from the bytes, because Chrome's artwork file has no extension. Missing, unreadable, oversized, non-image or vanished files fall back to a placeholder.

In the Blood version, which has no webview, an `http(s)` URL is downloaded with Blood's `pkg/http` and `pkg/tls` in a second thread, so the interface never waits for it. The URL comes from page content and is treated as hostile:

- only `http` and `https`, also after redirects (at most 5), and never from `https` back to `http`;
- loopback, private and link-local addresses are refused on every hop, so a page cannot make the clock call into the local network;
- at most 4 MiB, and 10 seconds for the whole download including redirects;
- only PNG, JPEG and WebP are decoded;
- certificates are checked against the system trust store.

A result is applied only if its track is still the one shown. The download starts when the track changes, even outside fullscreen, so the card is already filled when it appears. Blood's TLS is pre-alpha and unaudited; that risk is accepted because the only thing at stake is a cover image, the request carries no credential and the response is only ever decoded as an image. The client speaks TLS 1.3 only, connects over IPv4 only, ignores `HTTP_PROXY` and `SSL_CERT_FILE`, and keeps the placeholder whenever it cannot connect.

The Rust version hands the URL to the webview instead, so its binary has no HTTP client.

Turning off "Mostrar o que está tocando" drops the D-Bus connection and stops the poll, rather than leaving a worker subscribed to media it will not show.

Rejected alternatives:

- `playerctl` as a subprocess: extra runtime dependency, output parsing, and it hides the track identity needed to keep a paused player selected.
- Fetching remote artwork in the Rust version: adds an HTTP client and its proxy/TLS surface for something the webview already does.
- Doing MPRIS work in JavaScript: no session-bus access from the webview without another bridge.
- Showing the card in windowed or pinned mode: the widget is meant to stay small and quiet.

Consequences: building from source needs `dbus-devel`. The Blood RPM requires libdbus and `ca-certificates`. The feature depends on the browser's MPRIS support, so a browser without it is invisible. Progress and controls are limited to what each browser reports, and there is no per-player configuration or user-editable allowlist.
