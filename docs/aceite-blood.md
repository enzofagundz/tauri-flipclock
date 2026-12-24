# Aceite de paridade da versão em Blood

Blood 0.0.22. Levantamento das 54 histórias da spec, feito pela leitura do código e dos 163 testes. Nada foi executado na tela nem instalado neste levantamento.

Na coluna "Base": "teste" é teste automático que cobre o comportamento com fakes; "código" é só leitura do código; "manual" depende do [checklist](manual-checklist.md) para ser confirmado. As ressalvas estão em [`limitacoes-blood.md`](limitacoes-blood.md).

| História | Situação | Base |
|---|---|---|
| 1 HH:MM em cards | implementada | teste |
| 2 flip dos dígitos | implementada, visual simplificado | teste, manual |
| 3 12 ou 24 horas | implementada | teste |
| 4 dois dígitos e AM/PM | implementada | teste |
| 5 segundos | implementada | teste |
| 6 data | implementada | teste |
| 7 virada de minuto, hora e dia | implementada | teste |
| 8 volta de suspensão sem cascata | implementada | teste, manual |
| 9 data sem flip | implementada | teste |
| 10 menos movimento | parcial: lido só na abertura | teste, manual |
| 11 janela sem moldura | não implementada, documentada | |
| 12 fixado acima das janelas | implementada | código, manual |
| 13 canto com 24 px | implementada | teste, manual |
| 14 três tamanhos | implementada | teste |
| 15 nada cortado | implementada | teste, manual |
| 16 não reserva espaço | implementada | código, manual |
| 17 cliques fora passam | implementada pelo tamanho da superfície | código, manual |
| 18 aviso de reinício | implementada | teste |
| 19 sem layer-shell | implementada | teste, manual |
| 20 variável de ambiente | implementada | teste, manual |
| 21 tela cheia de janela ou fixado | implementada | teste, manual |
| 22 Esc volta ao canto | implementada | teste, manual |
| 23 botão no hover | implementada | teste, manual |
| 24 itens do menu | implementada | teste |
| 25 fechar o menu | implementada | teste |
| 26 `Ctrl+,` | implementada | teste, manual |
| 27 `Ctrl+Q` | implementada pelo `pkg/ui` | código, manual |
| 28 F11 e Esc | parcial: F11 não age no modo fixado | manual; o teste cobre o atalho do app, que o `pkg/ui` no Linux não entrega |
| 29 Tab com foco visível | implementada; o botão do menu aparece, sem anel | teste, manual |
| 30 mudanças na hora | implementada; reabre a janela em alguns casos | teste |
| 31 preferências sobrevivem | implementada | teste, manual |
| 32 arquivo ausente ou inválido | implementada | teste |
| 33 gravação com falha | implementada | teste |
| 34 configurações do Rust intactas | implementada | teste, manual |
| 35 instância única | implementada, sem trazer para frente | teste, manual |
| 36 textos em português | implementada | código |
| 37 card sob a data | implementada | teste, manual |
| 38 só em tela cheia | implementada, com ressalva em escala fracionária | teste, manual |
| 39 só Browsers permitidos | implementada | teste |
| 40 escolha do Player | implementada | teste |
| 41 capa ou espaço reservado | implementada, com restrições de rede | teste, manual |
| 42 progresso e tempos | implementada | teste, manual |
| 43 sem barra parada | implementada | teste, manual |
| 44 controles | implementada | teste, manual |
| 45 ícone segue o Player | implementada | teste |
| 46 desligar para de ler o D-Bus | implementada | teste, manual |
| 47 religar sem reiniciar | implementada | teste |
| 48 card preenchido ao abrir | implementada | teste, manual |
| 49 falhas não derrubam e são registradas uma vez | implementada; capa pode repetir o registro | teste, manual |
| 50 RPM com menu, ícone e licença | implementada | conteúdo do RPM, manual |
| 51 biblioteca gráfica no RPM | implementada (ligada ao binário) | `ldd` e conteúdo do RPM, manual |
| 52 remoção limpa | implementada | manual |
| 53 documento de limitações | feito | |
| 54 branch própria, Rust mantido | feito | `git` |

Relógio, armazenamento de configurações, janela, leitor de Players, download de capas e instância única são `service`s, com fakes nos testes. A camada real da janela (fonte, texturas e laço de eventos) fica em `main` e só o checklist a cobre.

Nenhuma história ficou sem implementação e sem registro. A 11 não foi implementada; a 10 e a 28 estão incompletas.

Fora das histórias, este levantamento achou diferenças para a versão em Rust que não estavam anotadas: falta de leitor de tela, modo janela redimensionável e sem "sempre no topo", e diferenças visuais. Todas foram para o documento de limitações.

## Decisão

Preenchida por quem usa o relógio, depois do checklist.

- Data:
- Resultado (aceito, aceito com pendências ou recusado):
- Pendências:
