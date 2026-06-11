# Car Jam Qt 6

Jogo Car Jam/Park Out em C++17 com Qt 6 Quick/QML.

## Funcionalidades

- Tabuleiro parametrizavel por nivel.
- Autocarros coloridos com capacidades 4, 6, 8 e 12.
- Tamanho visual do autocarro proporcional a capacidade.
- Direcao fixa: o autocarro so avanca para a frente.
- Movimento automatico ate uma plataforma livre da mesma cor.
- Embarque automatico de passageiros da mesma cor.
- Validacao de capacidade maxima.
- Saida automatica do autocarro apos embarque.
- Plataformas entre 4 e 8 por nivel.
- Vitoria quando todos os passageiros embarcam e todos os autocarros saem.
- Derrota/bloqueio quando ainda ha objetivos pendentes e nenhum autocarro pode mover.
- Restart, Undo, selecao de niveis, progresso persistente, melhor score e melhor tempo.
- Carregamento assincrono de nivel com QtConcurrent.
- UI responsiva em QML para desktop e touch/mobile.

## Arquitetura

- `Board`: dimensoes e limites do tabuleiro.
- `Bus`: autocarro, capacidade, direcao, estado e celulas ocupadas.
- `Passenger`: passageiro e cor.
- `Platform`: plataforma, cor e ocupacao.
- `Level`: definicao de nivel.
- `GameState`: estado mutavel do jogo.
- `GameController`: orquestracao, comandos da UI, undo, animacao temporal e progresso.
- `Persistence`: progresso, melhores tempos e melhores pontuacoes com `QSettings`.
- `Validation`: modulo funcional para validar movimentos e calcular pontuacao.

A UI QML nao contem regras de jogo; ela apenas apresenta propriedades expostas pelo `GameController` e chama comandos como `tapBus`, `restart`, `undo` e `selectLevel`.

## Como jogar

Clique ou toque num autocarro. Se houver caminho livre ate uma plataforma da mesma cor, ele avanca automaticamente, embarca passageiros corretos e sai do tabuleiro. O objetivo e remover todos os autocarros e embarcar todos os passageiros.

## Compilar

Requisitos:

- Qt 6 com Core, Gui, Quick, QML e Concurrent.
- CMake 3.16 ou superior.
- Compilador C++17.

```powershell
cmake -S . -B build
cmake --build build --config Release
```

O projeto usa Qt Quick, por isso pode ser adaptado para Windows, Linux, macOS, Android e iOS pelo kit Qt correspondente.
