<div align="center">

# NIVELA

**Nivelamento de projetor com ESP32, controlado pelo celular**

![ESP32](https://img.shields.io/badge/ESP32-Arduino-3b82f6?logo=espressif&logoColor=white) ![MPU6050](https://img.shields.io/badge/sensor-MPU6050-22d3ee) ![Servo](https://img.shields.io/badge/atuador-servo-34d399) ![Wi-Fi](https://img.shields.io/badge/Wi--Fi-Access%20Point-8b5cf6) ![Licença MIT](https://img.shields.io/badge/licen%C3%A7a-MIT-lightgrey)

</div>

O **Nivela** ajusta a inclinação de um projetor usando um **servo motor** e um **sensor MPU6050**. O ESP32 cria a própria rede Wi-Fi e serve uma página web: pelo celular você acompanha o ângulo em tempo real, escolhe o modo de operação e move o projetor manualmente.

## Sumário

- [Motivação](#motivação)
- [Funcionando](#funcionando)
- [Interface](#interface)
- [Funcionalidades](#funcionalidades)
- [Como funciona](#como-funciona)
- [Funcionamento mecânico](#funcionamento-mecânico)
- [Materiais](#materiais)
- [Ligações](#ligações)
- [Instalação](#instalação)
- [Como usar](#como-usar)
- [Configuração](#configuração)
- [Endpoints HTTP](#endpoints-http)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Editando a interface](#editando-a-interface)
- [Solução de problemas](#solução-de-problemas)
- [Próximos passos](#próximos-passos)
- [Equipe](#equipe)
- [Licença](#licença)

## Motivação

O grupo percebeu a **grande quantidade de projetores defeituosos na faculdade**. Substituir esses equipamentos ou contratar o conserto tem um custo alto.

Daí veio a ideia do Nivela: encontrar um meio **economicamente mais atrativo** para resolver o problema, usando componentes simples e baratos (ESP32, sensor MPU6050 e um servo motor) para controlar e nivelar o projetor.

## Funcionando

<div align="center">

<a href="docs/video/nivela-funcionamento.mp4"><img src="docs/img/demo.gif" width="640" alt="Nivela ajustando um projetor instalado no teto"></a>

<sub>Projetor instalado no teto sendo nivelado pelo Nivela (vídeo acelerado 2×). <a href="docs/video/nivela-funcionamento.mp4">Ver vídeo completo</a></sub>

</div>

## Interface

<div align="center">

| Modo manual | Modo automático |
| :---: | :---: |
| <img src="docs/img/interface-nova-manual.png" width="280" alt="Interface no modo manual"> | <img src="docs/img/interface-nova-auto.png" width="280" alt="Interface no modo automático"> |

</div>

## Funcionalidades

- **Rede própria:** o ESP32 funciona como ponto de acesso Wi-Fi, sem precisar de roteador.
- **Inclinação ao vivo:** um medidor mostra o ângulo (pitch) do projetor, atualizado a cada 0,6 s.
- **Três modos:** Manual, Automático Alto e Automático Médio.
- **Controle manual:** botões Subir/Descer movem o servo em passos de 5°, sem recarregar a página.
- **Bloqueio de segurança:** os botões do servo ficam bloqueados nos modos automáticos.
- **Status de conexão:** indicador Online/Offline mostra se o ESP32 está respondendo.
- **Interface responsiva:** pensada para celular, funciona também no computador.

## Como funciona

```
 MPU6050 ──I²C──► ESP32 ──PWM──► Servo ──fio de aço──► Projetor
                    │
                 Wi-Fi (AP)
                    │
                 Celular  ◄── página web (http://192.168.4.1)
```

1. **Calibração:** ao ligar, o ESP32 faz 200 leituras do giroscópio para calcular o offset e 200 leituras do acelerômetro para registrar o **ângulo inicial**. Deixe o projetor parado nesse momento.
2. **Leitura do ângulo:** a cada 50 ms, o pitch é calculado com um **filtro complementar** (98% giroscópio + 2% acelerômetro), que junta a resposta rápida do giroscópio com a estabilidade do acelerômetro.
3. **Modos automáticos:** a cada 500 ms, se o ângulo estiver fora da tolerância (±0,5°), o servo anda um passo em direção ao alvo.
4. **Interface web:** a página é servida pelo próprio ESP32 e consulta o ângulo pela rota `/pitch`.

## Funcionamento mecânico

<img src="docs/img/montagem.jpg" width="260" align="right" alt="Montagem do Nivela no suporte de teto">

A inclinação é feita por um **fio de aço** ligado ao servo motor:

1. O **servo** fica preso no alto do suporte de teto do projetor.
2. Um **fio de aço** liga o braço do servo à parte de trás do projetor.
3. Quando o servo gira, ele **puxa ou solta o fio**, e o projetor inclina em torno da articulação do próprio suporte.
4. O **MPU6050**, preso ao projetor, mede o ângulo resultante e fecha a malha de controle nos modos automáticos.

O fio de aço foi escolhido por ser **resistente, barato e não esticar** com o peso do projetor. Assim, cada passo do servo vira uma mudança de inclinação previsível. Também é uma solução simples de instalar em suportes que já existem.

<br clear="right">

## Materiais

| Qtd. | Componente | Observação |
| :---: | --- | --- |
| 1 | ESP32 DevKit | Qualquer placa ESP32 compatível com Arduino |
| 1 | Módulo MPU6050 | Acelerômetro + giroscópio (GY-521) |
| 1 | Servo motor | SG90/MG90S para projetores leves; MG996R para mais torque |
| 1 | Fonte 5 V | Recomendado para alimentar o servo |
| — | Fio de aço | Liga o braço do servo ao projetor e faz a inclinação |
| — | Jumpers e protoboard | |

## Ligações

<div align="center">
<img src="docs/img/ligacoes.svg" width="640" alt="Diagrama de ligações">
</div>

| MPU6050 | ESP32 |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

| Servo | Ligação |
| --- | --- |
| Sinal (laranja) | GPIO 13 do ESP32 |
| 5V (vermelho) | Fonte 5 V |
| GND (marrom) | GND da fonte **e** GND do ESP32 |

> [!IMPORTANT]
> O GND da fonte do servo precisa estar ligado ao GND do ESP32. Sem o terra comum, o servo não entende o sinal de controle.

> [!TIP]
> Fixe o MPU6050 no projetor (ou na base que inclina junto com ele). O sensor precisa medir a inclinação do próprio projetor.

## Instalação

### 1. Preparar a Arduino IDE

1. Instale a [Arduino IDE](https://www.arduino.cc/en/software).
2. Em **Arquivo → Preferências → URLs adicionais de gerenciadores de placas**, adicione:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. Em **Ferramentas → Placa → Gerenciador de placas**, instale **esp32** (Espressif Systems).

### 2. Instalar as bibliotecas

Em **Ferramentas → Gerenciar bibliotecas**, instale:

| Biblioteca | Autor |
| --- | --- |
| `MPU6050` | Electronic Cats |
| `ESP32Servo` | Kevin Harrington |

`Wire`, `WiFi` e `WebServer` já vêm com o pacote do ESP32.

### 3. Enviar o código

1. Baixe este repositório (**Code → Download ZIP**) ou clone:
   ```bash
   git clone https://github.com/marcogadelhaf/nivela.git
   ```
2. Abra `firmware/nivela/nivela.ino` na Arduino IDE. O arquivo `controle.h` abre junto, em outra aba.
3. Selecione a placa (ex.: **ESP32 Dev Module**) e a porta USB.
4. Clique em **Carregar**.
5. Abra o **Monitor Serial** em 115200 baud. Deve aparecer:
   ```
   WiFi criado!
   192.168.4.1
   Servidor HTTP iniciado!
   ```

<details>
<summary>Usando <code>arduino-cli</code></summary>

```bash
arduino-cli core install esp32:esp32
arduino-cli lib install "MPU6050" "ESP32Servo"
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/nivela
arduino-cli upload  --fqbn esp32:esp32:esp32 -p /dev/ttyUSB0 firmware/nivela
```

</details>

## Como usar

1. Ligue o ESP32 com o projetor parado e espere cerca de 2 s (calibração).
2. No celular, conecte na rede Wi-Fi **`Projetor`** (senha **`12345678`**).
3. Abra **http://192.168.4.1** no navegador.
4. Escolha um modo:

| Modo | O que faz |
| --- | --- |
| **Manual** | Você controla o servo com os botões **Subir** e **Descer** (5° por toque). |
| **Automático Alto** | O servo sobe até o ângulo alto configurado (`pitchAlto`). |
| **Automático Médio** | O servo desce até voltar ao ângulo registrado na calibração. |

> [!TIP]
> No celular, use **Adicionar à tela inicial** para abrir o Nivela como se fosse um app.

## Configuração

Os parâmetros ficam no começo de `firmware/nivela/nivela.ino`:

| Variável | Padrão | Descrição |
| --- | --- | --- |
| `ssid` | `"Projetor"` | Nome da rede Wi-Fi criada pelo ESP32 |
| `password` | `"12345678"` | Senha da rede (mínimo de 8 caracteres) |
| `servoPin` | `13` | Pino de sinal do servo |
| `angulo` | `90` | Posição inicial do servo (0–180°) |
| `passo` | `5` | Graus por movimento do servo |
| `tolerancia` | `0.5` | Margem de erro dos modos automáticos (°) |
| `delayMov` | `500` | Intervalo mínimo entre movimentos automáticos (ms) |
| `pitchAlto` | `91` | Ângulo alvo do modo Automático Alto (°) |
| `alpha` | `0.98` | Peso do giroscópio no filtro complementar |
| `dt` | `0.05` | Intervalo do loop usado no filtro (s) |

> [!WARNING]
> Troque a senha padrão `12345678` antes de usar o projeto em locais públicos.

## Endpoints HTTP

| Rota | Método | Resposta | Ação |
| --- | --- | --- | --- |
| `/` | GET | HTML | Página de controle |
| `/manual` | GET | 303 → `/` | Ativa o modo Manual |
| `/autoAlto` | GET | 303 → `/` | Ativa o modo Automático Alto |
| `/autoMedio` | GET | 303 → `/` | Ativa o modo Automático Médio |
| `/up` | GET | 303 → `/` | Sobe o servo um passo (só no modo Manual) |
| `/down` | GET | 303 → `/` | Desce o servo um passo (só no modo Manual) |
| `/pitch` | GET | texto | Ângulo atual com 2 casas decimais, ex.: `3.27` |

## Estrutura do projeto

```
nivela/
├── firmware/
│   └── nivela/
│       ├── nivela.ino        # sensor, filtro, servo, Wi-Fi e rotas HTTP
│       └── controle.h        # interface web (HTML/CSS/JS em PROGMEM)
├── web/
│   └── preview.html          # prévia da interface, abre sem o ESP32
├── tools/
│   └── gerar_preview.py      # gera web/preview.html a partir do controle.h
├── docs/
│   ├── img/                  # capturas de tela, GIF e diagrama de ligações
│   └── video/                # vídeo do projeto funcionando
├── LICENSE
└── README.md
```

## Editando a interface

A página fica em `firmware/nivela/controle.h`, dentro de uma *raw string* (`R"rawliteral( ... )rawliteral"`). Ao montar a página, o `handleRoot()` troca os marcadores abaixo:

| Marcador | Valor |
| --- | --- |
| `{{NOME_MODO}}` | `MANUAL`, `AUTOMÁTICO ALTO` ou `AUTOMÁTICO MÉDIO` |
| `{{CLASSE_MANUAL}}`, `{{CLASSE_ALTO}}`, `{{CLASSE_MEDIO}}` | `" on"` no modo ativo |
| `{{CLASSE_SERVO}}` | `" off"` quando os botões do servo devem ficar bloqueados |

Para ver as mudanças sem gravar no ESP32, gere a prévia e abra `web/preview.html` no navegador:

```bash
python3 tools/gerar_preview.py
```

A prévia simula o ESP32 (ângulo, botões e troca de modo) no próprio navegador.

## Solução de problemas

<details>
<summary><b>A rede "Projetor" não aparece</b></summary>

Confira no Monitor Serial (115200 baud) se apareceu `WiFi criado!`. Se a placa reinicia sozinha, a fonte pode estar fraca: alimente o servo por uma fonte 5 V separada.
</details>

<details>
<summary><b>A página não abre</b></summary>

Confirme que o celular está conectado na rede `Projetor` e acesse `http://192.168.4.1` (com `http`, não `https`). Alguns celulares trocam para os dados móveis quando a rede não tem internet: desative os dados móveis ou escolha "manter conexão".
</details>

<details>
<summary><b>O indicador fica "Offline"</b></summary>

O navegador não está recebendo resposta de `/pitch`. Verifique a conexão Wi-Fi e se o ESP32 continua ligado.
</details>

<details>
<summary><b>O ângulo fica em 0 ou não muda</b></summary>

O MPU6050 não está respondendo. Verifique SDA no GPIO 21, SCL no GPIO 22, VCC em 3V3 e o GND.
</details>

<details>
<summary><b>O servo treme ou não se move</b></summary>

Verifique a alimentação de 5 V e o GND comum com o ESP32. Servos pequenos não aguentam projetores pesados: use um modelo com mais torque.
</details>

<details>
<summary><b>O ângulo vai mudando sozinho com o tempo</b></summary>

A calibração foi feita com o projetor em movimento. Reinicie o ESP32 com tudo parado.
</details>

## Próximos passos

O Nivela ainda está com **cara de protótipo**: a eletrônica fica exposta e os fios estão presos de forma provisória. Os próximos passos planejados são:

- [ ] Deixar o acabamento mais bonito, com uma caixa (case) para a eletrônica
- [ ] Organizar e esconder a fiação no suporte
- [ ] Melhorar a fixação do servo e do fio de aço

## Equipe

<table>
  <tr>
    <td align="center"><a href="https://github.com/marcogadelhaf"><img src="https://github.com/marcogadelhaf.png" width="100" height="100" alt="Marco Gadelha"><br><sub><b>Marco Gadelha</b></sub></a></td>
    <td align="center"><a href="https://github.com/cauaaz"><img src="https://github.com/cauaaz.png" width="100" height="100" alt="Cauã Victor"><br><sub><b>Cauã Victor</b></sub></a></td>
    <td align="center"><a href="https://github.com/kennethdanielmoura"><img src="https://github.com/kennethdanielmoura.png" width="100" height="100" alt="Kenneth Daniel"><br><sub><b>Kenneth Daniel</b></sub></a></td>
  </tr>
</table>

## Licença

Distribuído sob a licença MIT. Veja [LICENSE](LICENSE).
