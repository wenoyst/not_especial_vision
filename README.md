Sobre o projeto

Pessoas com deficiência visual muitas vezes não percebem obstáculos e objetos perigosos no caminho a tempo. Este projeto é um assistente portátil que identifica esses objetos no ambiente e avisa o usuário por voz, além de descrever a cena ao redor quando necessário.

Por que dois modos? A detecção local (TinyML) é rápida, roda continuamente e não depende de internet, ideal para alertas de segurança. O modo com LLM é usado sob demanda, quando o usuário quer uma descrição mais rica do que está à sua frente.

Como funciona

O dispositivo começa em um menu inicial com duas opções, escolhidas por botão:

                     Menu inicial
                  ┌───────┴────────┐
             Botão 1            Botão 2
                  │                 │
                  ▼                 ▼
       Modo TinyML            Modo descrição (Gemini)
   (detecção contínua)     ┌────────┼────────┐
          │                ▼        ▼        ▼
   CNN no chip         Paisagem  Objeto    Normal
   (TensorFlow Lite)            próximo
          │                │        │        │
   alerta por voz          └────────┼────────┘
          │                         ▼
   botão de novo →          foto com configuração de câmera
   volta ao menu            + prompt específico do modo
                                    │
                                    ▼
                              Gemini API
                                    │
                                    ▼
                          TTS → áudio para o usuário
Modo 1 — Detecção contínua (TinyML)

Ao apertar o primeiro botão, o dispositivo entra em modo de detecção: uma CNN treinada com TensorFlow e convertida para TensorFlow Lite Micro roda no próprio ESP32, analisando a câmera continuamente e avisando o usuário quando reconhece um objeto perigoso. O modo continua ativo até o botão ser pressionado de novo, voltando ao menu inicial.

Modo 2 — Descrição da cena (Gemini)

Ao apertar o segundo botão, o usuário escolhe entre três tipos de captura. Cada um usa uma configuração de câmera diferente e um prompt diferente, adaptados à situação:

Opção	Configuração da câmera	O que o prompt pede ao Gemini
Paisagem	[ex.: foco distante, resolução maior]	[ex.: descrever o ambiente e possíveis obstáculos]
Objeto próximo	[ex.: foco próximo]	[ex.: identificar e descrever o objeto à frente]
Normal	[ex.: configuração padrão]	[ex.: descrição geral do que está na foto]

A foto é enviada com o prompt à Gemini API, e a resposta em texto é convertida em fala pelo Google Text-to-Speech.

Hardware
Seeed Studio XIAO ESP32-S3 Sense (com câmera)
Alto-falante genérico + amplificador
Modelo de detecção (TinyML)
Treino: TensorFlow, com conversão para TensorFlow Lite Micro para rodar no ESP32

Problemas
: [ex.: o modelo original não cabia na RAM; a quantização int8 reduziu o tamanho em X%]
Latência da API: [ex.: a detecção local passou a disparar o alerta antes da resposta do LLM]
[Outro desafio]: [como foi resolvido]
Como executar

Pré-requisitos: ESP-IDF vX.X, chave da Gemini API, credenciais do Google Cloud Text-to-Speech

[Coloque aqui um GIF ou link para um vídeo curto mostrando o dispositivo funcionando. Para projeto de hardware, isso vale mais que qualquer texto.]

C++, ESP-IDF, TensorFlow, TensorFlow Lite Micro, Gemini API, Google Text-to-Speech, CMake
umo de bateria]
Autores
Yago Bueno Costa
