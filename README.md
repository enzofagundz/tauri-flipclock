# Flipclock

Relógio flip para a área de trabalho no Linux. Cada dígito fica num cartão e vira como uma folha caindo. Pode ficar fixado num canto da tela (layer-shell, Wayland), mostra em tela cheia o que o navegador está tocando e é instalado por RPM no Fedora.

A versão atual desta branch é a escrita em Blood, em `blood/`. Ela ainda não foi aceita como substituta: o código em Rust, Tauri e TypeScript continua no repositório, sem alterações.

- [O que ficou de fora](docs/limitacoes-blood.md)
- [Checklist manual](docs/manual-checklist.md)
- [Situação do aceite](docs/aceite-blood.md)

## Requisitos

- Fedora 44, x86_64 com x86-64-v3, Wayland e um driver Vulkan.
- Para o modo fixado, um compositor com `zwlr_layer_shell_v1` (testado no COSMIC). Sem ele, o app abre em janela.
- Para desenvolver: Blood 0.0.22 em `~/.blood` e os pacotes abaixo.

```sh
sudo dnf install clang wayland-devel libxcb-devel libxkbcommon-devel freetype-devel \
  harfbuzz-devel fontconfig-devel dbus-devel rpm-build patchelf desktop-file-utils
```

## Desenvolvimento

Na primeira vez, instale o `wgpu-native` em `~/.local`:

```sh
./blood/tools/install-wgpu.sh
```

Depois, dentro de `blood/`:

```sh
export PATH="$HOME/.blood/bin:$PATH"
export BLOOD_CC="$HOME/.local/wgpu-native/bin/wgpu-cc"
blood build flipclock.main --release -o flipclock
./flipclock
```

`FLIPCLOCK_DISABLE_LAYER_SHELL=1 ./flipclock` força o modo janela. A organização do código está em [`blood/README.md`](blood/README.md).

## Testes

Com as mesmas variáveis, dentro de `blood/`:

```sh
blood test
blood check
blood lint *.blood app/*.blood domain/*.blood
```

O `blood test` passa mesmo que o `main` não compile, então rode também o `check`. O `blood lint` sem argumentos inclui avisos das dependências.

## Build e instalação

```sh
./blood/tools/build-rpm.sh
sudo dnf install ./blood/dist/flipclock-0.3.0-1.fc*.x86_64.rpm
```

O pacote instala o binário, a entrada de menu, os ícones, a fonte e as licenças. Ele substitui o RPM 0.2.0 da versão em Rust. Para remover:

```sh
sudo dnf remove flipclock
```

As preferências ficam em `~/.config/flipclock/preferencias.json` e sobrevivem à remoção. As da versão em Rust não são importadas nem alteradas.

## Controles

- Botão no canto superior esquerdo, que aparece com o ponteiro sobre o relógio (ou com Tab): menu com Configurações, Fixar ou Soltar, Tela cheia e Sair.
- `Ctrl+,` abre as configurações.
- `F11` alterna a tela cheia. No modo fixado, use o menu.
- `Esc` fecha o menu ou as configurações, ou sai da tela cheia.
- `Ctrl+Q` sai.
- `Tab` e `Shift+Tab` percorrem os controles.

Os atalhos exigem que o relógio esteja com o foco do teclado (clique nele). O clique direito não abre menu.

As configurações cobrem 12 ou 24 horas, segundos, data, Now Playing, fixar, canto e tamanho. Tudo vale na hora, menos fixar e soltar, que valem na próxima abertura.

## Now Playing

Em tela cheia, um card sob a data mostra o que um navegador permitido está tocando (Firefox, Zen, Chromium, Chrome ou Brave): rótulo, título, artista • álbum, capa, progresso e controles, conforme o navegador informar. Firefox e Zen não informam progresso. Outros players, como Spotify ou mpv, são ignorados.

Uma capa remota é baixada pelo próprio app, com o cliente HTTP e o TLS do Blood, que ainda são pre-alpha e não auditados. É o único acesso à rede. Desligar **Mostrar o que está tocando** encerra a leitura do D-Bus.

## Licença da fonte

A Roboto Condensed é distribuída sob a SIL Open Font License, em [`blood/assets/OFL.txt`](blood/assets/OFL.txt).

## Versão em Rust

Continua disponível até o aceite. Precisa de Rust 1.99 ou mais novo, Node.js 22 e:

```sh
sudo dnf install gtk3-devel webkit2gtk4.1-devel librsvg2-devel gtk-layer-shell-devel dbus-devel rpm-build patchelf
```

```sh
npm install
npm run tauri dev
npm test
cargo test --manifest-path crates/flipclock-core/Cargo.toml
cargo test --manifest-path src-tauri/Cargo.toml
cargo fmt --check --manifest-path src-tauri/Cargo.toml
cargo clippy --all-targets --manifest-path src-tauri/Cargo.toml
npm run tauri build
```

O RPM sai em `src-tauri/target/release/bundle/rpm/Flipclock-0.2.0-1.x86_64.rpm`. As configurações dela ficam em `~/.config/io.github.enzofagundz.flipclock/settings.json`. Nela o menu abre com o clique direito.
