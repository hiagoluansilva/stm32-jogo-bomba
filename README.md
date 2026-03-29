# stm32-jogo-bomba

Jogo de "bomba" com displays de 7 segmentos, chaves, buzzer e LEDs no STM32F4xx.

## Descrição

Projeto lúdico de jogo onde o jogador deve desarmar uma "bomba" acionando as chaves corretas antes que o contador chegue a zero. Exibe a contagem regressiva em dois displays de 7 segmentos multiplexados e utiliza buzzer e LEDs como feedback.

## Hardware

- Microcontrolador: STM32F4xx
- 2× Display 7 segmentos multiplexados
- 8× Chaves (PC0–PC7) — combinação secreta
- Buzzer: PC8
- LED verde (desarme): PC9
- LED amarelo (detonador): PC10

## Funcionamento

1. Chaves aleatórias são embaralhadas (`suffle`)
2. Contador regressivo (99 → 00) exibido nos displays
3. Jogador deve acionar as chaves na sequência correta (`safe[]`)
4. Acerto → desarmado; Erro → explosão (buzzer + LED)

## Timers

| Timer | Função |
|-------|--------|
| TIM9 | Contagem regressiva principal |
| TIM10 | Multiplexação dos displays |
| TIM11 | Aceleração do timer |

## IDE

Atollic TrueSTUDIO 9.3

## Escola

Centro Tecnológico Liberato — Novo Hamburgo/RS
