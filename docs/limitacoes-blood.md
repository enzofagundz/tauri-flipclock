# Limitações da versão em Blood

Verificado com Blood 0.0.22 em Fedora, COSMIC sobre Wayland. Todos os itens abaixo valem para essa versão; ao trocar de versão do Blood ou do `pkg/ui`, confira de novo.

A situação de cada história da spec está em [`aceite-blood.md`](aceite-blood.md), e o que só dá para conferir na tela, em [`manual-checklist.md`](manual-checklist.md).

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

A instância única é um `flock` em `$XDG_RUNTIME_DIR/flipclock.lock`, liberado pelo app assim que a última janela fecha e, se o processo morrer antes, pelo kernel. Sem `XDG_RUNTIME_DIR`, ou se a trava não puder ser criada, o app abre sem a proteção.

### A tela cheia do modo fixado usa outra janela

O `pkg/ui` não alterna a tela cheia de uma superfície layer-shell. O relógio fecha a superfície fixada e abre uma janela comum em tela cheia; ao sair, fecha a janela e reabre a superfície no mesmo canto. No COSMIC a sequência funciona e as duas janelas recebem o foco do teclado ao abrir.

### O app deduz a tela cheia pelo tamanho da janela

O `pkg/ui` não informa se a janela está em tela cheia. O app compara o tamanho da janela com o do monitor e, quando isso muda, atualiza o rótulo do menu e o Esc. É assim que ele acompanha o F11 e os atalhos do compositor. No COSMIC, em um monitor de 1920x1080 com escala 1, a detecção funcionou na entrada e na saída.

Com escala fracionária (125%, 150%) o `pkg/ui` informa um tamanho de monitor menor que o real e a comparação nunca confere. Monitor girado também não confere. Nesses casos, depois de um F11 no modo janela, o app continua achando que o estado anterior vale: o menu mostra o rótulo antigo, o card do Now Playing não aparece e Esc não sai da tela cheia. Para sair, use F11 de novo. A tela cheia pedida pelo menu não passa por essa comparação.

### F11 é consumido pelo `pkg/ui` no Linux

O shell Linux do `pkg/ui` trata F11 (sem modificadores) sozinho e não entrega a tecla ao app (`linux/shell_linux.c`, `key_down_sym_repeat`). No modo janela ele alterna a tela cheia e o app percebe pelo tamanho (acima). Na janela de tela cheia aberta a partir do modo fixado, F11 sai da tela cheia e o relógio volta fixado.

No modo fixado F11 não faz nada, porque a superfície layer-shell não tem tela cheia e a tecla não chega ao app. A história 28 da spec fica incompleta nesse caso: use "Tela cheia" no menu. Ainda não conferido com a tecla real.

Ctrl+Q segue o mesmo caminho e encerra o app, que é o comportamento desejado.

### O botão do menu fica quase transparente, não oculto

O `pkg/ui` não dá foco de teclado a um nó com opacidade zero. Fora do hover e do foco o botão é desenhado com opacidade de 0,4%, que não se vê.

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

### Os controles do Now Playing são desenhados com triângulos

Os ícones de faixa anterior, tocar, pausar e próxima faixa são triângulos num canvas, sem antialiasing.

Enquanto algum Browser estiver tocando, a posição é consultada relendo todos os Players a cada 1 s, e não só o selecionado como na versão em Rust. Com todos pausados ou parados não há consulta periódica: o app depende dos sinais do D-Bus, e um Player que mude de estado sem emitir `PropertiesChanged` só é percebido no sinal seguinte.

### O download de capas remotas tem restrições

O cliente HTTP e o TLS do Blood são pre-alpha e não auditados. Ele só fala TLS 1.3 e só conecta por IPv4: uma capa servida apenas em TLS 1.2 ou IPv6 fica no espaço reservado. Endereços locais e privados são recusados de propósito, então a capa de um servidor de mídia na rede local não carrega. `HTTP_PROXY` e `SSL_CERT_FILE` são ignorados.

A recusa de certificado vencido, ainda não válido, com nome errado, de autoridade desconhecida e autoassinado foi conferida contra um servidor TLS 1.3 local. Revogação não é verificada contra OCSP nem CRL.

As capas, locais e remotas, são carregadas uma de cada vez numa tarefa paralela. Se um download travar, a capa da faixa seguinte pode esperar até 10 s. O limite de 10 s vale para o download inteiro: foi conferido contra um servidor TLS 1.3 local que entrega cabeçalho ou corpo aos poucos, com e sem redirecionamento.

### O processo pode demorar até 10 s para terminar depois de sair

O cancelamento de tarefas do Blood não interrompe um `connect` TCP em andamento. Ao sair enquanto uma capa tenta conectar a um endereço que não responde, as janelas fecham e a trava de instância única é liberada na hora, mas o processo só termina quando o limite do download acaba (medido: 9,1 s). Travas no TLS, nos cabeçalhos ou no corpo são canceladas em cerca de 0,1 s.

### Não há suporte a leitor de tela

A versão em Rust, por ser um webview, expõe nomes e estados a leitores de tela. O `pkg/ui` tem um adaptador AT-SPI no Linux, mas ele está desligado no próprio pacote (`linux/a11y_linux.c`: a capacidade fica fechada até o registro no barramento estar completo).

### O modo janela não pede para ficar acima e pode ser redimensionado

A versão em Rust pede "sempre no topo" no modo janela, que o COSMIC no Wayland ignora, e impede o redimensionamento. O `pkg/ui` não oferece o primeiro e abre a janela comum como redimensionável. O relógio continua centralizado, mas não muda de tamanho junto com a janela. Para ficar acima das outras janelas, use o modo fixado.

### Diferenças visuais em relação à versão em Rust

- O fundo é de uma cor só, sem o brilho radial no topo.
- O separador é o caractere ":" da fonte, e não dois pontos desenhados.
- A data usa o peso Bold em vez de Regular, porque só há um arquivo de fonte. A data e o AM/PM não têm espaçamento entre letras.
- O painel de configurações não tem as linhas separadoras nem os títulos em maiúsculas. Caixas e botões de opção são desenhados pelo app, porque o `checkbox` do `pkg/ui` usa um símbolo que não existe no Linux.
- A barra de progresso salta a cada atualização, sem a transição de 250 ms.
- O menu abre pelo botão que aparece no hover, sempre no canto superior esquerdo do relógio. O clique direito não chega ao app.

### Falhas de capa podem ser registradas mais de uma vez

Cada falha é escrita no `stderr` uma vez enquanto a faixa é a mostrada. Se o card alternar para outro Player e voltar, a capa é pedida de novo e uma nova falha é registrada de novo.

### Comportamentos observados e não investigados

- No modo janela em mosaico (tiling), o tamanho que o COSMIC devolve ao sair da tela cheia diminuiu 24 pt a cada ciclo (912, 864, 840, 816).
- Pela leitura do C do `pkg/ui`, se o compositor fechar a superfície fixada (por exemplo, ao desconectar o monitor), o app encerra. Não foi testado.

## Não verificadas

Estes pontos estão implementados, mas não foram conferidos na tela ou com o aparelho real. Todos têm item no checklist.

- F11, Esc, Ctrl+, e Ctrl+Q com teclas reais.
- Cliques ao lado do relógio fixado chegando à janela de baixo. A superfície tem exatamente o tamanho do relógio, então é o esperado.
- O relógio fixado não reservar espaço. O app usa a zona exclusiva padrão (0) do `pkg/ui`.
- O caminho sem layer-shell de verdade. No COSMIC só dá para simular com `FLIPCLOCK_DISABLE_LAYER_SHELL=1`.
- A recusa de certificados não foi refeita contra um servidor público.
- Instalação, atualização e remoção do RPM.
