# Nivela

Controle de nivelamento de projetor com **ESP32**, sensor **MPU6050** e **servo motor**, operado pelo celular através de uma página web servida pelo próprio ESP32.

| Modo manual | Modo automático |
| --- | --- |
| ![Interface no modo manual](docs/img/interface-nova-manual.png) | ![Interface no modo automático](docs/img/interface-nova-auto.png) |

## Como funciona

1. O ESP32 cria uma rede Wi-Fi própria (`Projetor`, senha `12345678`).
2. Ao ligar, o MPU6050 é calibrado e o ângulo inicial (pitch) é registrado.
3. Conectado à rede, abra `http://192.168.4.1` no navegador.
4. Escolha o modo:
   - **Manual** — sobe/desce o servo em passos de 5°.
   - **Automático Alto** — move o servo até atingir o ângulo alto configurado.
   - **Automático Médio** — move o servo de volta ao ângulo inicial.

A página mostra a inclinação em tempo real (consultando `/pitch`) e bloqueia os botões do servo fora do modo manual.

## Estrutura

```
firmware/nivela/
  nivela.ino      # lógica: sensor, filtro complementar, servo e servidor web
  controle.h      # página HTML/CSS/JS da interface (PROGMEM)
web/
  preview.html    # prévia da interface para abrir no navegador, sem ESP32
tools/
  gerar_preview.py  # gera web/preview.html a partir do controle.h
docs/img/         # capturas de tela
```

## Hardware

| Componente | Ligação |
| --- | --- |
| MPU6050 | I²C — SDA no GPIO 21, SCL no GPIO 22 (padrão do ESP32) |
| Servo | Sinal no GPIO 13 |

## Compilando

Na Arduino IDE (ou `arduino-cli`):

1. Instale o pacote de placas **esp32** (Espressif).
2. Instale as bibliotecas **MPU6050** (Electronic Cats / I2Cdevlib) e **ESP32Servo**.
3. Abra `firmware/nivela/nivela.ino`, selecione sua placa ESP32 e faça o upload.

## Endpoints

| Rota | Ação |
| --- | --- |
| `/` | Página de controle |
| `/manual`, `/autoAlto`, `/autoMedio` | Troca o modo |
| `/up`, `/down` | Move o servo (somente no modo manual) |
| `/pitch` | Ângulo atual em texto puro |

## Editando a interface

A interface fica em `firmware/nivela/controle.h`. Depois de alterá-la, gere a prévia e abra `web/preview.html` no navegador:

```bash
python3 tools/gerar_preview.py
```
