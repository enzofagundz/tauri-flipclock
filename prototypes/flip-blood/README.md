# PROTÓTIPO descartável: flip do ticket 04

```sh
./prototypes/flip-blood/run.sh           # janela; S câmera lenta, P pausa
./prototypes/flip-blood/run.sh live 5000 # fecha sozinha após 5 s
./prototypes/flip-blood/run.sh frames    # PNGs sem janela em /tmp/opencode/blood-flip/
```

Requer a preparação de `blood/README.md`. `glyphs.blood` foi gerado por
`python3 -I gen_glyphs.py ../../blood/assets/RobotoCondensed-Bold.ttf`.

Pergunta: qual abordagem desenha o flip? A: imagem achatada. B: imagem em 17 tiras
(perspectiva). C: triângulos. D: triângulos com borda suavizada. Veredito: pendente.
