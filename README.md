# Gateto

Pet virtual que passeia num chaveiro (ESP32 + telinha) e volta para casa no computador.

Inspirado na ideia do projeto **Pestinha**, de mille-okws:
https://github.com/mille-okws/pestinha

## Licença

Copyright (c) 2026 cbreder

Este projeto é distribuído sob a licença MIT. O texto completo está no
arquivo [`LICENSE`](LICENSE).

SPDX-License-Identifier: MIT

### Créditos

A ideia de um pet virtual que vive na área de trabalho veio do Pestinha
(mille-okws). O Gateto foi escrito do zero: nenhum código, arte, texto
ou nome do Pestinha foi usado. Toda a arte deste projeto é própria.

## Sistema

Windowns 11


## Visão

Gateto é meu pet virtual pessoal, a ideia é ele ir desenvolvendo sua personalidade baseado em interações comigo, quero ele rodando na minha tela principal independente do programa aberto nela. Gateto é curioso e adora saber o que esta se passando na tela, mas por ser pequeno as vezes precisa de uma ajudinha, eu o arrasto até a parte da tela que esta acontecendo algo que o chamou atenção. 

O lar dele é meu computador peter, onde ele fica e costuma brincar, dormir e receber carinho e atenção.

Gateto não pode escrever nos programas da tela apenas interagir com certos programas que eu der permissão.

Minha intensão é reescrever o projeto pestinha criando o meu gateto baseado na ideia de um pet virtual.

## Requisito

- Funcionais (RF): o que ele faz.
    RF01 - Fica na tela principal, sobre qualquer programa.
    RF02 - Ele pode ler o que esta na tela (revisar)
    RF03 - Ele consegue andar pelos cantos da tela exemplo: ficar de cabeça para baixo no topo da tela.
    RF04 - Ele pode pedir para dormir.
        1 - Ele deita no canto da tela e dorme.
        2 - Dá tchau e dorme fora da tela.
    RF05 - Pode receber e pedir carinho.
        1 - Ao passar o mouse (velocidade a definir) por cima parte superior da cabeça dele (tela quadrada) ele recebe um cafune = emoção feliz e aconchegado.
        2 - Passar o mouse (velocidade a definir) no rosto dele (meio da tela/cabeça) sente cosquinha = emoção divertida mais incomoda um pouco.
    RF06 - Quando se clicar e soltar ele sente isso como cutucar =  incomodo leve que chama atenção.
    RF07 - Quando Clicar e segurar você consegue arrastar ele pela tela.
        1 - Caso ele tenha pedido para ver algo = emoção se diverte.
        2 - Caso ele seja arrastado rapido (velocidade a definir) = assusta, intencidade do susto propocional a velocidade.
    RF08 - Quando quiser brincar de pegar ele fica correndo atrás do ponteiro do mouse = emoção feliz, se fizer muito fica cansado e precisa sentar ou dormir (consequencia chamada estamina baixa).
    RF09 - Ele pode aparecer com uma bolinha para você jogar para ele buscar = emoção feliz mas risco da consequencia estamina baixa.
    RF10 - Onde você clica nele vai ditar a forma como ele vai ser levantado do chão, se puxar pela perna ele pode ficar de cabeça para baixo.

 
- Não funcionais (RNF): as regras e limites.
  RNF01 — O Gateto nunca deve digitar ou clicar dentro de outros programas. 

