# Checklist manual da versão em Blood

Para executar no Fedora 44 com COSMIC sobre Wayland, usando o RPM final. Os testes automáticos não cobrem o compositor, o teclado real, a libdbus, a rede nem o pacote. O checklist da versão em Rust está no histórico da `main`.

Marque o que passar. O que falhar vai para as pendências em [`aceite-blood.md`](aceite-blood.md). O que já se sabe que não funciona está em [`limitacoes-blood.md`](limitacoes-blood.md).

Para ver as mensagens de erro, abra pelo terminal com `flipclock`.

## Instalação

- [ ] `sudo dnf install ./blood/dist/flipclock-0.3.0-1.fc44.x86_64.rpm` conclui e substitui o pacote 0.2.0, se ele estiver instalado.
- [ ] O Flipclock aparece no menu de aplicativos com o ícone e abre por ali.
- [ ] O app abre sem depender de `~/.local/wgpu-native` (renomeie a pasta, abra e desfaça).
- [ ] `rpm -ql flipclock` mostra a fonte e as licenças, inclusive a OFL da Roboto Condensed.

## Aparência e flip

- [ ] Os dígitos aparecem em Roboto Condensed Bold, sem aviso de fonte no terminal.
- [ ] Na virada do minuto, só os dígitos que mudam viram, com a folha caindo, e a aparência é aceitável nos três tamanhos.
- [ ] Com segundos ligados, eles viram a cada segundo sem engasgo.
- [ ] Suspenda por mais de 2 segundos e volte: os valores são ajustados sem cascata de flips.
- [ ] Ligue a redução de movimento (ou desligue as animações) no sistema, reabra e veja os dígitos trocarem sem flip. Anote se o ajuste do COSMIC tem efeito.
- [ ] À meia-noite a data muda sem flip.

## Modo janela

- [ ] A primeira abertura é em modo janela, com a moldura do COSMIC, mostrando HH:MM.
- [ ] A hora continua certa na virada de minuto e de hora.
- [ ] O botão do menu aparece com o ponteiro sobre o relógio e some quando o ponteiro sai, sem cobrir os dígitos.
- [ ] Com Tab, o botão aparece com o foco e Enter abre o menu.
- [ ] O menu tem Configurações, Fixar, Tela cheia e Sair. Fecha com clique fora e com Esc.
- [ ] `Ctrl+,` abre as configurações; Tab e Shift+Tab chegam a todos os controles com foco visível; Esc fecha.
- [ ] 12 horas mostra dois dígitos e AM/PM; 24 horas esconde o AM/PM.
- [ ] Segundos, data e tamanho valem na hora, sem cortar nada.
- [ ] F11 entra e sai da tela cheia; Esc sai; o rótulo do menu acompanha.
- [ ] Em mosaico (tiling), entre e saia da tela cheia algumas vezes e anote se a janela encolhe.
- [ ] `Ctrl+Q` e **Sair** encerram.

## Modo fixado

- [ ] Fixar mostra o aviso de reinício; ao reabrir, o relógio está fixado.
- [ ] Soltar mostra o aviso de reinício; ao reabrir, está em modo janela.
- [ ] Depois de Fixar ou Soltar, o aviso continua ao mudar outra opção e ao reabrir o painel, e some ao desfazer a escolha.
- [ ] Em cada um dos quatro cantos, o relógio fica a 24 px das duas bordas, e a troca vale na hora.
- [ ] Pequeno, Médio e Grande, com segundos, data e AM/PM ligados, não cortam nada.
- [ ] O relógio fica acima de um terminal e de um navegador com foco.
- [ ] Uma janela maximizada usa a área toda, sem espaço reservado para o relógio.
- [ ] Cliques logo ao lado do retângulo do relógio chegam à janela de baixo.
- [ ] Depois de clicar no relógio, `Ctrl+,` e `Ctrl+Q` funcionam.
- [ ] **Tela cheia** no menu ocupa o monitor e o flip continua. Esc devolve o relógio ao mesmo canto. Repita saindo com F11.
- [ ] F11 com o relógio fixado não faz nada (limitação conhecida).
- [ ] O menu e as configurações funcionam na tela cheia.
- [ ] Se houver um segundo monitor, desconecte aquele em que o relógio está e anote se o app encerra.
- [ ] `WAYLAND_DEBUG=1 flipclock 2>log` e `grep layer log` mostram a camada overlay (3), a âncora do canto e margens de 24.

## Sem layer-shell e preferências

- [ ] `FLIPCLOCK_DISABLE_LAYER_SHELL=1 flipclock` abre em janela; o menu mostra **Fixar (indisponível)** e o painel explica.
- [ ] Preferências continuam valendo depois de reabrir.
- [ ] Com `~/.config/flipclock/preferencias.json` inválido, o app abre com os padrões e avisa no terminal.
- [ ] Com a pasta `~/.config/flipclock` sem permissão de escrita, mudar uma opção mostra o erro e volta ao valor anterior.
- [ ] O `~/.config/io.github.enzofagundz.flipclock/settings.json` da versão em Rust não mudou.

## Instância única

- [ ] Abrir de novo pelo terminal avisa que já está em execução e sai; só há um relógio.
- [ ] Abrir de novo pelo menu do sistema não cria outro relógio (a janela existente não vem para frente, limitação conhecida).
- [ ] Depois de `kill -9`, o app abre normalmente.
- [ ] Saia enquanto uma capa remota ainda carrega e abra de novo em seguida: o app abre.

## Now Playing (tela cheia)

- [ ] Toque algo no Chrome e entre em tela cheia: o card já aparece preenchido sob a data, com `CHROME`, título e artista • álbum. Ao sair, some. Em janela e fixado, nunca aparece.
- [ ] Faixa sem álbum e sem artista não deixa separador nem linha vazia.
- [ ] Um título muito longo termina em "…" e cabe em uma linha.
- [ ] No Firefox e no Zen, o card aparece sem a linha de progresso.
- [ ] No Chrome e no Brave, a barra e os tempos avançam ao tocar, congelam ao pausar e continuam de onde pararam.
- [ ] Transmissão ao vivo não mostra linha de progresso.
- [ ] Numa playlist, faixa anterior e próxima agem no navegador. Os controles que o navegador não permite não aparecem.
- [ ] Tocar e pausar pelo card: o ícone segue o estado do navegador.
- [ ] Os controles do card são alcançados com Tab, com foco visível.
- [ ] Com dois navegadores, o que está tocando vence; com os dois pausados, fica o último ativo; ao fechar o último, o card some.
- [ ] Só com Spotify, Rhythmbox ou mpv, nenhum card aparece.
- [ ] Capa local aparece; faixa sem capa mostra o espaço reservado; ao trocar de faixa, a capa troca.
- [ ] Capa remota `https` (servidor com TLS 1.3 e IPv4) aparece depois do espaço reservado, e o relógio não trava enquanto isso.
- [ ] Desligar **Mostrar o que está tocando** esconde o card. Com `busctl --user monitor`, não há mais chamadas `Properties.GetAll` do Flipclock para `org.mpris.MediaPlayer2`.
- [ ] Religar traz o card de volta sem reiniciar. Desligado, continua desligado após reabrir.
- [ ] Matar o navegador durante o uso ou ficar sem rede não derruba o relógio, e o terminal não repete a mesma falha sem parar.

## Remoção

- [ ] `sudo dnf remove flipclock` tira o binário, a entrada do menu, os ícones, a fonte e as licenças.
- [ ] `~/.config/flipclock/preferencias.json` continua lá.
- [ ] Para voltar à versão em Rust, instale o RPM 0.2.0 de novo e confira que as configurações antigas estão lá.
