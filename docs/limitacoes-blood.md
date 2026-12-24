# Limitações da versão em Blood

Verificado com Blood 0.0.22 em Fedora, COSMIC sobre Wayland.

## Confirmadas

### A janela tem moldura

A janela comum do `pkg/ui` pede decoração ao compositor, e o COSMIC desenha a barra de título com minimizar, maximizar e fechar. O modo janela sem moldura (história 11 da spec) não está disponível.

### A fonte precisa ser um TTF estático

`sh.font` recebe o caminho de um arquivo e registra apenas a primeira instância dele. A Roboto Condensed usada pela versão em Rust é um WOFF2 variável (peso padrão 400), então, pelo código do `pkg/ui`, carregada direto ela sairia em Regular e o peso pedido seria ignorado.

A versão em Blood distribui `blood/assets/RobotoCondensed-Bold.ttf`, que carrega e aparece na janela. O arquivo foi gerado a partir do WOFF2 do repositório (subconjunto latino) com fontTools 4.69.1:

```sh
fonttools ttLib -o var.ttf src/assets/fonts/roboto-condensed-latin.woff2
fonttools varLib.instancer var.ttf wght=700 --update-name-table -o blood/assets/RobotoCondensed-Bold.ttf
```

A licença é a OFL, em `blood/assets/OFL.txt`.

### O build relaxa uma verificação de segurança do Blood

O Blood compila o C de pacotes externos com `-fno-gnu-inline-asm`, e o `pkg/ui` no Linux usa assembly inline. Sem contornar, o build falha com `GNU-style inline assembly is disabled`.

O wrapper `blood/tools/wgpu-cc`, usado como `BLOOD_CC`, remove essa flag. Isso vale para todas as dependências compiladas, não só para o `pkg/ui`. O `pkg/ui` não é modificado.

### `Window.run_with` não aceita um `on` que chama serviços

Por isso o app usa um laço próprio. A estrutura está descrita em `blood/README.md`.

### Abrir de novo não traz a janela para frente

A segunda abertura avisa no `stderr` que o Flipclock já está em execução e encerra, mas a janela existente continua onde estava. No Wayland, levantar uma janela depende do protocolo `xdg-activation`, que o `pkg/ui` não implementa (não há nenhuma referência a ele no código do pacote). Pelo menu do sistema, a segunda abertura não mostra aviso nenhum.

A instância única é um `flock` em `$XDG_RUNTIME_DIR/flipclock.lock`, liberado pelo kernel quando o processo morre. Sem `XDG_RUNTIME_DIR`, ou se a trava não puder ser criada, o app abre sem a proteção.

### A tela cheia do modo fixado usa outra janela

O `pkg/ui` não alterna a tela cheia de uma superfície layer-shell. O relógio fecha a superfície fixada e abre uma janela comum em tela cheia; ao sair, fecha a janela e reabre a superfície no mesmo canto. No COSMIC a sequência funciona e as duas janelas recebem o foco do teclado ao abrir.

### O app não sabe quando o compositor muda a tela cheia

O `pkg/ui` não informa se a janela está em tela cheia. No modo janela, se a tela cheia for encerrada ou iniciada por um atalho do compositor, o próximo Esc pode reentrar em tela cheia; F11 continua alternando.

### F11 é consumido pelo `pkg/ui` no Linux

O shell Linux do `pkg/ui` trata F11 (sem modificadores) sozinho e não entrega a tecla ao app. No modo janela ele alterna a tela cheia sem o app saber, então Esc não sai dela; use F11 de novo. No modo fixado a tecla não faz nada, porque a superfície layer-shell não tem tela cheia. Visto no código de `linux/shell_linux.c` (`key_down_sym_repeat`); ainda não conferido com a tecla real.

Ctrl+Q segue o mesmo caminho e encerra o app, que é o comportamento desejado.

### O painel de configurações aumenta a janela

O `pkg/ui` no Wayland não redimensiona uma superfície layer-shell aberta, e o relógio é pequeno demais para o painel. Ao abrir o painel, ou ao mudar canto, escala, segundos ou data, a janela é fechada e aberta de novo no tamanho necessário. No modo janela, o compositor pode reposicioná-la.

### O flip é desenhado com imagens em tiras

O `pkg/ui` não gira nem distorce nós. Cada meia folha que cai é cortada em 17 tiras horizontais, desenhadas como imagens de larguras e alturas diferentes para imitar a perspectiva de 700 px. As laterais inclinadas são, na verdade, pequenos degraus. A sombra externa do cartão, a borda interna de 1 px, a sombra da folha que cai e o sombreado suave junto à dobra da versão em Rust não foram reproduzidos.

Os dígitos são rasterizados pelo próprio `pkg/ui` numa janela sem tela, na escala do monitor, e lidos de volta com `read_pixels`. Na primeira passagem o texto saiu numa fonte diferente da registrada; renderizar cada dígito duas vezes resolveu. A causa não foi investigada.

O `pkg/ui` aceita no máximo 256 imagens. Por isso só as folhas em movimento têm tiras carregadas: 20 imagens por tamanho de cartão mais 102 de tiras.

Se as texturas não puderem ser preparadas, os dígitos são mostrados como texto, sem animação.

### A preferência por menos movimento é lida só na abertura

O `pkg/ui` não a detecta no Linux. O app consulta o portal de configurações do desktop com `busctl`, uma vez ao abrir: `org.gnome.desktop.a11y.interface reduced-motion` igual a `reduce`, ou `org.gnome.desktop.interface enable-animations` falso, desligam o flip. Uma mudança com o app aberto só vale depois de reiniciar. Sem `busctl` ou sem portal, o relógio anima. Não foi verificado se alguma configuração do COSMIC altera esses valores.

### O card do Now Playing não usa reticências nativas

O `View.text` do `pkg/ui` só quebra linha. O card corta cada linha por uma estimativa da largura dos caracteres e acrescenta "…", então o corte pode sobrar ou, em textos com letras muito largas, passar para uma segunda linha. O espaçamento entre letras do rótulo, o peso Regular da linha de artista e álbum e a borda de 1 px do card também não foram reproduzidos.

## A verificar

- Região de entrada do layer-shell.
