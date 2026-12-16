/*
Mesmo arquivo:
TESTE_SERVIDOR_WEB_ESP32.ino

Código do Mestre (ESP32) que forma o par com o slave do arquivo:
MEGA_SLAVE__ESP32_MASTER__MEGA_CODE_14_HC_vfinal_web.ino
*/

/*
  CONFIGURANDO O WIFI DA ESP32 SEM MEXER NO CÓDIGO
  https://youtu.be/KnED-ZTHh3U

  Como usar o WifiManager com ESP32 e ESP8266
  https://arduinoecia.com.br/como-usar-o-wifimanager-com-esp32-e-esp8266/
*/

#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WiFiManager.h> // Biblioteca WiFiManager (por tzapu)

#define SLAVE_ADDRESS 0x08
#define TOTAL_VAGAS 14
#define LIMIAR_OCUPADA_CM 10 // Ocupada se distancia > 0 e < 10 cm

// Ajuste SDA e SCL conforme sua placa ESP32
#define SDA_PIN 21
#define SCL_PIN 22

WebServer server(80);

uint8_t distancias[TOTAL_VAGAS] = {0};
unsigned long ultimoPollI2C = 0;
const unsigned long INTERVALO_I2C_MS = 1000;

// ==========================================
// PÁGINA WEB COMPLETA EM RAW STRING (HTML/CSS/JS)
// ==========================================
const char html_page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-BR">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Estacionamento Inteligente - ESP32</title>
    <!-- Tailwind CSS CDN -->
    <script src="https://cdn.tailwindcss.com"></script>
    <!-- Lucide Icons -->
    <script src="https://unpkg.com/lucide@latest"></script>
    <style>
        @import url('https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700&display=swap');
        body { font-family: 'Inter', sans-serif; }
        .spot-transition { transition: all 0.3s ease-in-out; }
    </style>
</head>
<body class="bg-slate-900 text-slate-100 min-h-screen flex flex-col items-center justify-between p-4 md:p-8">

    <!-- Cabeçalho -->
    <header class="w-full max-w-6xl bg-slate-800/80 backdrop-blur border border-slate-700/60 rounded-2xl p-6 mb-6 shadow-xl flex flex-col md:flex-row items-center justify-between gap-4">
        <div class="flex items-center gap-3">
            <div class="p-3 bg-blue-600/20 border border-blue-500/30 rounded-xl text-blue-400">
                <i data-lucide="car" class="w-8 h-8"></i>
            </div>
            <div>
                <h1 class="text-2xl font-bold tracking-tight text-white">Smart Parking ESP32</h1>
                <p class="text-xs text-slate-400">Monitoramento de 14 Vagas em Tempo Real (Limiar &lt; 10 cm)</p>
            </div>
        </div>

        <!-- Estatísticas do Estacionamento -->
        <div class="flex gap-4">
            <div class="bg-slate-900/60 border border-slate-700/60 px-4 py-2 rounded-xl text-center">
                <span class="block text-xs text-slate-400">Total</span>
                <span class="text-xl font-bold text-white">14</span>
            </div>
            <div class="bg-emerald-950/40 border border-emerald-500/30 px-4 py-2 rounded-xl text-center">
                <span class="block text-xs text-emerald-400 font-medium">Livres</span>
                <span id="stat-livres" class="text-xl font-bold text-emerald-400">-</span>
            </div>
            <div class="bg-rose-950/40 border border-rose-500/30 px-4 py-2 rounded-xl text-center">
                <span class="block text-xs text-rose-400 font-medium">Ocupadas</span>
                <span id="stat-ocupadas" class="text-xl font-bold text-rose-400">-</span>
            </div>
        </div>
    </header>

    <!-- Visualização Superior do Estacionamento -->
    <main class="w-full max-w-6xl bg-slate-800/50 border border-slate-700/60 rounded-3xl p-6 md:p-10 shadow-2xl relative mb-6">
        <!-- Grid de 14 Vagas -->
        <div class="grid grid-cols-2 sm:grid-cols-4 lg:grid-cols-7 gap-4 relative z-10">
            <div id="vagas-container" class="contents"></div>
        </div>
    </main>

    <!-- Rodapé e Controles -->
    <footer class="w-full max-w-6xl flex flex-col sm:flex-row items-center justify-between text-xs text-slate-400 border-t border-slate-800 pt-4 gap-2">
        <div class="flex items-center gap-2">
            <span class="w-2.5 h-2.5 rounded-full bg-emerald-500 animate-pulse"></span>
            <span>Sistema Conectado ao ESP32 via I2C (Atualização automática a cada 2s)</span>
        </div>
        <p>Desenvolvido para ESP32 & Tailwind CSS</p>
    </footer>

    <!-- Script de Lógica e Comunicação com ESP32 -->
    <script>
        const TOTAL_VAGAS = 14;
        lucide.createIcons();

        const container = document.getElementById('vagas-container');
        for (let i = 0; i < TOTAL_VAGAS; i++) {
            const numVaga = String(i + 1).padStart(2, '0');
            container.innerHTML += `
                <div id="spot-${i}" class="spot-transition bg-slate-900/80 border-2 border-slate-700 rounded-2xl p-4 flex flex-col items-center justify-between h-44 shadow-lg">
                    <div class="w-full flex justify-between items-center">
                        <span class="text-xs font-bold text-slate-400">VAGA ${numVaga}</span>
                        <span id="badge-${i}" class="text-[10px] font-semibold px-2 py-0.5 rounded-full">--</span>
                    </div>
                    <div id="icon-${i}" class="my-auto text-slate-600">
                        <i data-lucide="car" class="w-10 h-10"></i>
                    </div>
                    <div class="text-center">
                        <span id="text-${i}" class="block text-xs font-semibold text-slate-400">Verificando...</span>
                        <span id="dist-${i}" class="block text-[11px] text-slate-500">-- cm</span>
                    </div>
                </div>
            `;
        }
        lucide.createIcons();

        function atualizarStatus() {
            fetch('/status')
                .then(response => response.json())
                .then(data => {
                    let livres = 0;
                    let ocupadas = 0;

                    data.vagas.forEach((vaga, i) => {
                        const card = document.getElementById(`spot-${i}`);
                        const badge = document.getElementById(`badge-${i}`);
                        const icon = document.getElementById(`icon-${i}`);
                        const text = document.getElementById(`text-${i}`);
                        const dist = document.getElementById(`dist-${i}`);

                        if (!card || !badge || !icon || !text || !dist) return;

                        dist.textContent = vaga.distancia === 0 ? "Sem eco (0 cm)" : `${vaga.distancia} cm`;

                        if (vaga.ocupada) {
                            ocupadas++;
                            card.className = "spot-transition bg-rose-950/20 border-2 border-rose-500/60 rounded-2xl p-4 flex flex-col items-center justify-between h-44 shadow-lg shadow-rose-950/30";
                            badge.className = "text-[10px] font-semibold px-2 py-0.5 rounded-full bg-rose-500/20 text-rose-400 border border-rose-500/30";
                            badge.textContent = "OCUPADA";
                            icon.className = "my-auto text-rose-500";
                            text.className = "text-xs font-semibold text-rose-400";
                            text.textContent = "Veículo Presente";
                        } else {
                            livres++;
                            card.className = "spot-transition bg-emerald-950/20 border-2 border-emerald-500/60 rounded-2xl p-4 flex flex-col items-center justify-between h-44 shadow-lg shadow-emerald-950/30";
                            badge.className = "text-[10px] font-semibold px-2 py-0.5 rounded-full bg-emerald-500/20 text-emerald-400 border border-emerald-500/30";
                            badge.textContent = "LIVRE";
                            icon.className = "my-auto text-emerald-500/40";
                            text.className = "text-xs font-semibold text-emerald-400";
                            text.textContent = "Disponível";
                        }
                    });

                    document.getElementById('stat-livres').textContent = livres;
                    document.getElementById('stat-ocupadas').textContent = ocupadas;
                })
                .catch(err => console.error("Erro ao buscar dados do ESP32:", err));
        }

        setInterval(atualizarStatus, 2000);
        atualizarStatus();
    </script>
</body>
</html>
)rawliteral";

// ==========================================
// FUNÇÕES I2C E SERVIDOR WEB
// ==========================================
void atualizarDistanciasI2C() {
  uint8_t recebidos = Wire.requestFrom(SLAVE_ADDRESS, TOTAL_VAGAS);

  if (recebidos == TOTAL_VAGAS) {
    for (uint8_t i = 0; i < TOTAL_VAGAS; i++) {
      distancias[i] = Wire.read();
    }
    /*
    for (uint8_t i = 0; i < TOTAL_VAGAS; i++) {
      Serial.printf("Vaga %u: %u cm\n", i + 1, distancias[i]);
    }
    Serial.println("---");
    */
  } else {
    while (Wire.available()) {
      Wire.read();
    }
    //Serial.printf("Falha I2C: esperados %d bytes, recebidos %u\n", TOTAL_VAGAS, recebidos);
  }
}

void handleRoot() {
  server.send_P(200, "text/html", html_page);
}

void handleStatus() {
  String json = "{ \"vagas\": [";
  for (int i = 0; i < TOTAL_VAGAS; i++) {
    uint8_t d = distancias[i];
    bool ocupada = (d > 0 && d < LIMIAR_OCUPADA_CM);

    json += "{\"ocupada\":";
    json += (ocupada ? "true" : "false");
    json += ",\"distancia\":";
    json += String(d);
    json += "}";

    if (i < TOTAL_VAGAS - 1) json += ", ";
  }
  json += "] }";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  // Inicializa barramento I2C como Mestre
  Wire.begin(SDA_PIN, SCL_PIN, 100000);

  // Inicialização do WiFiManager
  WiFiManager wm;

  // wm.resetSettings();

  bool res = wm.autoConnect("Estacionamento-Config", "tele2026");

  if (!res) {
    Serial.println("Falha ao conectar ou tempo esgotado. Reiniciando...");
    ESP.restart();
  }

  Serial.println("\nConectado com sucesso ao Wi-Fi!");
  Serial.print("IP do ESP32: http://");
  Serial.println(WiFi.localIP());

  // Primeira leitura I2C imediata
  atualizarDistanciasI2C();
  ultimoPollI2C = millis();

  // Rotas do Servidor HTTP
  server.on("/", handleRoot);
  server.on("/status", handleStatus);

  server.begin();
  Serial.println("Servidor HTTP iniciado.");
}

void loop() {
  server.handleClient();

  unsigned long agora = millis();
  if (agora - ultimoPollI2C >= INTERVALO_I2C_MS) {
    ultimoPollI2C = agora;
    atualizarDistanciasI2C();
  }
}