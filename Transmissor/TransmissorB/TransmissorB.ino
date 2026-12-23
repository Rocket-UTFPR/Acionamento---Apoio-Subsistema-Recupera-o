
#include <WiFi.h>
#include <esp_now.h>

// Endereço de broadcast para os testes
uint8_t enderecoDestino[] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

// Mesma estrutura utilizada pelo receptor
typedef struct {
  bool ledLigado;
} Mensagem;

Mensagem dadosEnviados;

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Erro ao iniciar ESP-NOW");
    return;
  }

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, enderecoDestino, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Erro ao adicionar receptor");
    return;
  }

  Serial.println("Transmissor pronto.");
}

void loop() {
  if (Serial.available() > 0) {

    uint8_t comando = Serial.read();

    if (comando == 1 || comando == '1') {
      dadosEnviados.ledLigado = true;
    }
    else if (comando == 0 || comando == '0') {
      dadosEnviados.ledLigado = false;
    }
    else {
      return;
    }

    esp_err_t resultado = esp_now_send(
      enderecoDestino,
      (uint8_t *)&dadosEnviados,
      sizeof(dadosEnviados)
    );

    if (resultado == ESP_OK) {
      Serial.println("Comando enviado.");
    } else {
      Serial.println("Erro no envio.");
    }
  }
}
