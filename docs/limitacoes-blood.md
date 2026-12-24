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

## A verificar

- Trazer para frente a instância já aberta.
- Detectar a preferência por menos movimento.
- Layer-shell, região de entrada e reabertura da janela.
- Aparência do flip.
