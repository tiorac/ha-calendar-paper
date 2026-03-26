# ha-calendar-paper

Firmware em **Arduino / PlatformIO** para **ESP32** que mostra a **agenda do Home Assistant** num **painel de tinta eletrónica a 7 cores** (GxEPD2 `565c`), com data/hora via **NTP** e interface em **português**.

## O que faz

- Liga-se ao **Wi‑Fi**, sincroniza a hora com **NTP** (`GMT_OFFSET` configurável) e pede eventos ao **Home Assistant** pela API REST de calendários (`/api/calendars/<entity_id>`).
- Desenha uma **vista de calendário** com os próximos eventos (com hora de início/fim) e indicação de **qualidade do sinal Wi‑Fi**.
- No **rodapé**: até **3 eventos de dia inteiro** que incluam **hoje**; se não houver nenhum, pode mostrar uma **citação** (JSON remoto ou texto predefinido).
- **Atualiza o ecrã** no próximo instante **HH:01** (primeiro minuto de cada hora), para reduzir refrescos no e‑paper.
- Se o Wi‑Fi cair, mantém a **última agenda desenhada** durante **alguns minutos** (`AGENDA_WIFI_LOST_AFTER_MINUTES`); depois mostra o ecrã de desligado e tenta voltar a ligar.

## Hardware previsto

- **Placa**: ESP32 (ambiente PlatformIO: `firebeetle32` — DFRobot FireBeetle ESP32).
- **Ecrã**: painel **GxEPD2_565c** (7 cores), ligado aos pinos definidos em `include/settings.h`:

| Sinal | GPIO |
|-------|------|
| CS    | 2    |
| DC    | 22   |
| RST   | 21   |
| BUSY  | 13   |

Se usar outra placa ou ligação diferente, ajuste estes pinos no `settings.h` (ou em `settings_private.h` se sobrescrever por lá).

## Dependências (PlatformIO)

Definidas em `platformio.ini`:

- [GxEPD2](https://registry.platformio.org/libraries/ZinggJM/GxEPD2)
- [Adafruit GFX](https://registry.platformio.org/libraries/adafruit/Adafruit%20GFX%20Library)
- [ArduinoJson](https://registry.platformio.org/libraries/bblanchon/ArduinoJson)

## Configuração

### 1. Wi‑Fi e Home Assistant

Edite `include/settings.h` (ou crie **`include/settings_private.h`**, que é incluído automaticamente e está no `.gitignore` para não commitar segredos).

Defina:

- `WIFI_SSID` / `WIFI_PASSWORD`
- `HOME_ASSISTANT_BASE_URL` — URL base **sem barra no fim** (ex.: `https://seu-home-assistant.duckdns.org`)
- `HOME_ASSISTANT_TOKEN` — [token de longa duração](https://www.home-assistant.io/docs/authentication/) (Bearer)
- `HOME_ASSISTANT_CALENDAR_ENTITIES` — IDs das entidades de calendário, **separados por vírgula** (ex.: `calendar.pessoal,calendar.trabalho`)

O firmware valida a configuração: URL não vazia, token que não pareça placeholder, lista de calendários não vazia e **diferente** do exemplo `calendar.exemplo`.

### 2. Fuso horário

- `GMT_OFFSET` — offset em **horas** em relação a UTC (ex.: `-3` para Brasil).

### 3. Rodapé (citação opcional)

- `FOOTER_QUOTE_URL` — URL HTTP(S) que devolve JSON com `"frase"` e `"autor"`. Se estiver vazio, usa o texto predefinido no código.

### 4. Tempos (opcional)

- `AGENDA_WIFI_LOST_AFTER_MINUTES` — quantos minutos mostrar a agenda em cache após perder Wi‑Fi (predefinição: 5).
- `AGENDA_REFRESH_MINUTES` — usado como *fallback* de intervalo se o relógio NTP não estiver disponível (predefinição: 60).

### 5. Segurança HTTPS

O código usa `WiFiClientSecure` com `setInsecure()` (sem validação estrita do certificado). Para uso em rede local ou túnel confiável isso costuma ser aceitável; em produção avalie certificados adequados.

## Como compilar e gravar

Com [PlatformIO](https://platformio.org/) instalado (CLI ou extensão no VS Code/Cursor), na pasta do projeto:

```bash
pio run -e firebeetle32
pio run -e firebeetle32 -t upload
```

Monitor série (115200 baud, como em `platformio.ini`):

```bash
pio device monitor -b 115200
```

## Modos de teste de hardware

Em `include/settings.h` pode descomentar **um** destes (não os dois ao mesmo tempo; o `main.cpp` falha a compilação se ambos estiverem definidos):

- `TEST_WIFI` — só tenta ligar ao Wi‑Fi e imprime IP/RSSI na série.
- `TEST_SCREEN` — inicializa o ecrã e corre um teste de faixas de cor.

Para a aplicação normal, mantenha **ambos comentados**.

## Estrutura do código (resumo)

| Área | Ficheiros principais |
|------|----------------------|
| Entrada | `src/main.cpp` — delega em `app_*` ou testes |
| Fluxo da app | `src/app.cpp` — Wi‑Fi, NTP, HA, desenho |
| Ecrã | `src/display_manager.cpp`, `src/components/*` |
| Home Assistant | `src/home_assistant_helper.cpp` |
| Hora | `src/datetime_helper.cpp` |
| Citação do rodapé | `src/footer_quote.cpp` |

## Licença

Este projeto está licenciado sob a **MIT License** — ver o ficheiro [`LICENSE`](LICENSE) (Copyright (c) 2026 Ricardo Coelho).
