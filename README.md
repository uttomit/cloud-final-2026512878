# Scenario S11: Rare Books Library — Cloud & IoT Final Project

## 1. Student & Project Information
- **Name:** Roy Uttom (로이 우톰)
- **Student ID:** 2026512878
- **Scenario:** S11 — Rare Books Library
- **Customer:** A university library that stores rare books. Damp air causes brown "foxing" spots on pages, so the library monitors dew point and humidity.
- **Device ID:** `s11-2026512878`
- **Sending interval:** 60 seconds
- **Wokwi project:** https://wokwi.com/projects/483284611338493953
- **Demo video (max 5 min, unlisted):** [https://drive.google.com/file/d/1yEx47qiOKTmUUQrPeN8-dlZe71V1wi2q/view?usp=sharing]

---

## 2. Architecture and Data Flow

```text
Wokwi ESP32-S3 + DHT22 (every 60 s, one MQTT connection)
   │  MQTT over TLS (8883), application/json, utf-8
   ▼
Azure IoT Hub (uttom-s11-iot-hub)
   ├─ route ─► Blob Storage (container "sensordata")   raw archive
   ├─ route ─► built-in events endpoint
   └─ Event Grid system topic "iothub-events"
          └─ subscription "hot-temp-to-logicapp"
             filter: NumberGreaterThan data.body.humidity 55
                 └─► Logic App ─► alert email

Device ─ HTTP POST ─► Function "SaveData" (processTelemetry role)
                         ├─► Cosmos DB (SenseCloudDB / SensorData)
                         └─► Azure SignalR Service (hub "sensors")
                                    │
   negotiate / getReadings / getHistory (HTTP Functions)
                                    ▼
                  Dashboard (HTML + Chart.js + SignalR client)

Azure Monitor metric alert (IoT Hub telemetry messages) ─► email if silent 15 min
```

[CHECK: the last log shows the device sends over MQTT. Confirm in your sketch whether it still also POSTs to the Function URL. If processing happens another way, correct the "Device ─ HTTP POST" line. Describe only what you built.]

**Flow**
1. **Firmware (`firmware/`):** ESP32-S3 + DHT22 in Wokwi. It keeps one MQTT connection to IoT Hub open and reconnects only if the connection drops. Every 60 s it sends JSON with `deviceId`, `scenario` ("S11"), `temperature`, `humidity`, `msgCount`, `timestamp`.
2. **Archive:** An IoT Hub message route stores raw messages in Blob container `sensordata`. A second route keeps the built-in events endpoint working.
3. **Alert:** IoT Hub publishes telemetry events to Event Grid. The subscription `hot-temp-to-logicapp` filters `humidity > 55` and calls the Logic App, which emails `[S11] Library ALERT: <temperature> C, <humidity> %`.
4. **Processing (`functions/SaveData`):** validates input, calculates `dewPoint` and `status` on the server, writes to Cosmos DB and pushes the reading to SignalR. This Function plays the `processTelemetry` role.
5. **API:** `getReadings` (latest readings), `getHistory` (time range, extension C3), `negotiate` (SignalR connection). CORS allows the dashboard origin.
6. **Dashboard (`dashboard/`):** loads recent readings once, then updates live over SignalR (no polling).
7. **Silent device:** an Azure Monitor metric alert on the IoT Hub emails me when no telemetry arrives for 15 minutes. It also sends a "resolved" email when data returns.

---

## 3. Resource Inventory

All resources carry `course = cloud-final` and `scenario = S11`.

| Resource name | Type | Tier / Plan | Region | Tags |
|---|---|---|---|---|
| S11-ResourceGroup | Resource group | n/a | Japan East | course=cloud-final, scenario=S11 |
| uttom-s11-iot-hub | IoT Hub | [CHECK: Free F1 or Standard] | Japan East | course=cloud-final, scenario=S11 |
| iothub-events | Event Grid system topic + subscription `hot-temp-to-logicapp` | n/a | Japan East | [CHECK tags] |
| s11-2026512878 | Function App (Node.js, Windows) | [Consumption] | Japan East | course=cloud-final, scenario=S11 |
| s11-2026512878 | Cosmos DB (SenseCloudDB / SensorData) | Free tier, 1000 RU/s | [region] | course=cloud-final, scenario=S11 |
| sensecloud-signalr-s11 | SignalR Service | Free_F1 | [region] | course=cloud-final, scenario=S11 |
| s11resourcegroup93f6 | Storage account (container `sensordata`) | [Standard LRS] | Japan East | course=cloud-final, scenario=S11 |
| [Logic App name] | Logic App | Consumption | [region] | course=cloud-final, scenario=S11 |
| [S11] Library ALERT | Azure Monitor metric alert rule | n/a | [region] | [CHECK tags] |
| [Action group] | Action group (email) | n/a | Global | [CHECK tags] |

Budget alert: `[budget name]` in Cost Management ([amount], alert at 80 %).

---

## 4. Derived Metric: Dew Point

```
g        = ln(RH / 100) + (17.62 × T) / (243.12 + T)
dewPoint = (243.12 × g) / (17.62 − g)        rounded to 2 decimals
```

Stored in Cosmos DB as `dewPoint`. The rounded value selects `status`:

| dewPoint (rounded) | status | Dashboard colour |
|---|---|---|
| below 2 | DRY | [colour] |
| 2 up to (not including) 10 | SAFE | [colour] |
| 10 or higher | FOXING RISK | red |

### Test vectors

| T (°C) | RH (%) | Expected | My result | Status | Email alert |
|---|---|---|---|---|---|
| 20 | 45 | 7.70 | [confirm] | SAFE | No |
| 21 | 70 | 15.32 | [confirm] | FOXING RISK | Yes |

Observed: 24 °C / 40 % → 9.56 (SAFE); 24 °C / 60 % → 15.75 (FOXING RISK); 21.3 °C / 71 % → 15.83 (FOXING RISK, alert email sent).

### Dashboard widget
"Dew point, last 10 readings" shows the minimum and maximum dewPoint of the last 10 readings, computed in the browser (example: Min 9.56 °C, Max 15.83 °C).

---

## 5. Extension C3: History API and Chart

**What it does:** `getHistory?from=<epoch>&to=<epoch>` returns readings in a time range. The dashboard has From/To pickers and a **Load history** button that draws a line chart of `dewPoint`.

**How it works:** the dashboard converts From/To to epoch seconds, calls `/api/getHistory`, a Cosmos DB input binding reads the newest 1000 readings with `_ts`, the Function filters by `_ts` and sorts them, and Chart.js draws the line.

**Why I chose it:** it reuses the Cosmos DB and HTTP Function skills from the labs and needs no new container, so it stays inside the free-tier 1000 RU/s.

---

## 6. Problems I Met and How I Solved Them

1. **Function host not running (`%IoTHubEventHubName%` does not resolve).** An Event Hub–triggered function had no app settings. I removed it and the host started.
2. **SignalR binding failed.** The `AzureSignalRConnectionString` app setting was missing. Adding it fixed the binding.
3. **Dashboard stuck on "Loading…" (`Identifier 't' has already been declared`).** New code was pasted over old code. I replaced the file with one clean copy.
4. **CORS blocked the dashboard.** I added the Live Server origin `http://127.0.0.1:5500` in Function App CORS.
5. **`getHistory` HTTP 500 (`property doesn't exist`).** The `{Query.from}` binding expression failed before my code ran. I read the newest 1000 readings and filtered by `_ts` in code.
6. **History chart showed 0 readings.** Old documents had no `dewPoint` and the range was wrong. I sent new readings and returned `_ts`.
7. **MQTT reconnect problem.** The serial log showed `failed, rc=-2` after a send. [CHECK: describe your fix, e.g. reconnect only when `!client.connected()`.]

---

## 7. Repository Structure

```text
cloud-final-2026512878/
├── firmware/        sketch.ino, diagram.json, wokwi-link.txt
├── functions/       SaveData, negotiate, getReadings, getHistory (index.js, function.json)
├── dashboard/       dashboard.html
├── logicapp/        workflow.json
├── docs/evidence/   screenshots
├── .gitignore
└── README.md
```

All function keys and `code=` URLs are replaced by placeholders.

---

## 8. Evidence (`docs/evidence/`)

All keys, connection strings and tokens are blurred or removed.

| # | File | Shows |
|---|---|---|
| 1 | `01-wokwi-serial.png` | Wokwi serial monitor showing messages being sent over MQTT |
| 2 | `02-iot-hub-metrics.png` | IoT Hub `uttom-s11-iot-hub` overview and metrics showing messages received |
| 3 | `03-blob-archive.png` | Blob container `sensordata` with archived raw message files |
| 4 | `04-cosmos-document.png` | Cosmos DB Data Explorer: one document with `dewPoint` and `status` |
| 5 | `05-function-log.png` | `SaveData` log stream (the `processTelemetry` role): `dewPoint=9.56 status=SAFE`, SignalR 202, run Succeeded |
| 6 | `06-dashboard-live.png` | Dashboard with live data, status colour and the min/max dew point widget |
| 7 | `07-logicapp-alert-email.png` | Logic App alert email with subject `[S11] Library ALERT: 21.3 C, 71 %` |
| 8 | `08-azure-monitor-silent-alert.png` | Silent-device alert email from Azure Monitor |
| 9 | `09-extension.png` | Extension C3: dew point history chart for a chosen From/To range |
| 10 | `10-cost-management.png` | Cost Management showing remaining credit |

All keys, connection strings and tokens are blurred or removed.

---

**Roy Uttom — Student ID 2026512878 — Scenario S11**