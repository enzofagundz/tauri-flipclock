# Flipclock em Blood

Reescrita do Flipclock em Blood 0.0.22 com `pkg/ui`. A versão em Rust continua na raiz do repositório. Limitações em [`docs/limitacoes-blood.md`](../docs/limitacoes-blood.md); conferência na tela em [`docs/manual-checklist.md`](../docs/manual-checklist.md).

## Preparação

1. Blood 0.0.22 em `~/.blood` (`export PATH="$HOME/.blood/bin:$PATH"`) e Clang.
2. Pacotes de desenvolvimento de Wayland, XCB, xkbcommon, FreeType, HarfBuzz, Fontconfig e D-Bus.
3. `wgpu-native`:

```sh
./tools/install-wgpu.sh
```

O script baixa o release oficial v29.0.1.1, confere o SHA-256 e instala em `~/.local/wgpu-native` os headers, a biblioteca estática e o wrapper `bin/wgpu-cc`. O wrapper precisa ficar em `bin/` ao lado de `include/`: é assim que o Blood aceita headers fora do pacote. Rode o script de novo depois de alterar `tools/wgpu-cc`.

## Comandos

Dentro de `blood/`:

```sh
export BLOOD_CC="$HOME/.local/wgpu-native/bin/wgpu-cc"
blood test
blood check
blood lint *.blood app/*.blood domain/*.blood
blood build flipclock.main --release -o flipclock
./flipclock
```

O relógio abre em modo janela. Com o ponteiro sobre ele aparece, no canto superior esquerdo, o botão do menu (Configurações, Fixar ou Soltar, Tela cheia, Sair); pelo teclado, Tab e Enter. `Ctrl+,` abre as configurações e `Ctrl+Q` sai; o relógio precisa estar com o foco do teclado (clique nele). "Fixar na tela" vale na abertura seguinte e prende o relógio no canto escolhido. `FLIPCLOCK_DISABLE_LAYER_SHELL=1` força o modo janela. Sobre o F11, veja as limitações.

O binário procura a fonte em `../share/flipclock/` e em `assets/`, relativos à pasta onde ele está. Gere-o dentro de `blood/`.

## Preferências

Ficam em `$XDG_CONFIG_HOME/flipclock/preferencias.json` (sem a variável, `~/.config`), separadas do `settings.json` da versão em Rust. Campo ausente ou inválido volta ao padrão, e a gravação troca o arquivo de uma vez.

## RPM

Com a preparação acima feita, além de `rpm-build`, `patchelf` e `desktop-file-utils`:

```sh
./tools/build-rpm.sh
sudo dnf install ./dist/flipclock-0.3.0-1.fc*.x86_64.rpm
sudo dnf remove flipclock
```

O script compila o binário e monta o pacote em `dist/`. A versão vem de `package.blood` e é maior que a do RPM do Tauri, então a instalação substitui o pacote antigo. Para reinstalar a mesma versão, use `sudo dnf reinstall`.

O pacote instala o binário, a entrada de menu, os ícones, a fonte em `/usr/share/flipclock` e as licenças em `/usr/share/licenses/flipclock`. O `wgpu-native` é ligado estaticamente. A remoção não apaga as configurações do usuário. O binário exige um processador x86-64-v3.

## Organização

| Pasta | Conteúdo |
|---|---|
| `domain/` | `flipclock.domain`: funções puras, sem serviços; a capa usa `pkg/image` |
| `app/` | `flipclock.app`: estado, mensagens, `draw`, `on`, `turn`, o card, o leitor de Players e o download de capas |
| `main.blood` | fonte, serviços reais, as tarefas do leitor e do download e o laço |
| `mpris.blood`, `c/` | `SessionBus` sobre a libdbus: a ponte FFI e o shim C |
| `surface.blood` | abre o relógio fixado (layer-shell, no canto escolhido) ou em janela, e sonda o layer-shell |
| `textures.blood` | rasteriza os dígitos, envia as imagens do flip e lê a preferência por menos movimento |

## Laço

Todo comportamento segue a mesma estrutura:

- `draw` e `on` são puros. `on` só altera o estado. Para pedir um efeito (gravar configurações, reabrir a janela, comandar um Player), ele registra o pedido no estado.
- `app.turn` é o único ponto da interface que usa serviços: lê o mundo externo (relógio, Players), envia as mensagens correspondentes e executa os pedidos registrados.
- `app.show_until_exit` pede janelas ao serviço `app.Windows` até que uma delas peça para sair, e então libera a trava do serviço `app.SingleInstance`, antes de `main` esperar as tarefas paralelas. A janela real é a camada `Windows.Screen`, em `main`.
- `main` abre a janela descrita por `State.window_spec` (modo, tamanho e canto) e a anuncia com `.Opened`. Quando `State.needs_reopen` pede outra (tela cheia a partir do fixado, canto, escala, segundos, data ou o painel de configurações), fecha a janela e abre outra, com um `Scene` novo, o mesmo `State` e o mesmo foco no painel.
- Para cada janela, `main` repete `turn`, `step_host_with`, `present` e `poll_inputs_with`, com espera de até 200 ms (8 ms enquanto há um flip).
- O Now Playing é lido fora do laço. `main` roda `app.run_reader` numa tarefa paralela, que mantém uma conexão privada com o D-Bus de sessão enquanto a opção está ligada e envia um `PlayersReport` por um canal quando um sinal chega ou a cada 1 s (a posição não gera sinal). `turn` liga e desliga o leitor por outro canal (`Players.Link`), que também leva os comandos dos controles do card, e recebe os relatórios.
- Quando a faixa mostrada muda, `turn` pede a capa (`mpris:artUrl`) pelo serviço `app.Covers`. `app.run_cover_loader`, em outra tarefa paralela, lê a capa local (`file://`) ou baixa a remota (`http` ou `https`), e `flipclock.domain.cover_from_bytes` confere o tamanho e o conteúdo (PNG, JPEG ou WebP) e a reduz a um quadrado. O download vai até 4 MiB e 10 s, sem endereços locais ou privados, e o resultado de uma faixa que já não é a mostrada é descartado. Sem capa utilizável, o card mostra um espaço reservado.
- Entre `turn` e `step_host_with`, `main` envia as texturas pedidas por `State.card_faces`, `State.wanted_strips` e `State.cover` e invalida o `Scene`. O envio precisa da janela, por isso não é um serviço.

Os testes usam um `ui.Scene` com `FakeShell`, fornecem serviços fake, chamam `turn` e conferem o texto desenhado. Teclas e cliques entram por `w.input_with`, seguidos de `turn` quando houver efeito.
