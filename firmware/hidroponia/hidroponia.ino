// =============================================================
//  Sistema de Hidroponia de Alface – monitoramento de pH e TDS
//  Iniciação Científica – Engenharia de Computação – Unijorge
//  Equipe: Patrícia da Silva Carvalho e Joaquim Bulhões
//  Orientador: Prof. Gilson Amorim Carvalho
//
//  Versão integrada: lê os sensores de pH e TDS ao mesmo tempo,
//  filtra o ruído com mediana, avalia a solução nutritiva e envia
//  os dados pela Serial em CSV:
//    tempo_ms,tensao_ph,ph,ec_us_cm,tds_ppm,status
//  Opcionalmente mostra os valores em um LCD 16x2 I2C.
// =============================================================
#include "config.h"

#if USAR_LCD
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(LCD_ENDERECO, LCD_COLUNAS, LCD_LINHAS);
#endif

// Buffers circulares com as últimas leituras de cada sensor
int amostrasPh[NUM_AMOSTRAS];
int amostrasTds[NUM_AMOSTRAS];
int indiceAmostra = 0;
bool bufferCheio = false;

unsigned long ultimaAmostra = 0;
unsigned long ultimaExibicao = 0;

// Coeficientes da reta de calibração do pH (pH = inclinacao * V + intercepto)
float inclinacaoPh = 0;
float interceptoPh = 0;

// -------------------------------------------------------------
//  Funções auxiliares
// -------------------------------------------------------------

// Retorna a mediana de um vetor sem alterar o original.
float mediana(const int *valores, int quantidade) {
  int copia[NUM_AMOSTRAS];
  for (int i = 0; i < quantidade; i++) copia[i] = valores[i];

  // Ordenação por inserção (suficiente para poucas amostras)
  for (int i = 1; i < quantidade; i++) {
    int atual = copia[i];
    int j = i - 1;
    while (j >= 0 && copia[j] > atual) {
      copia[j + 1] = copia[j];
      j--;
    }
    copia[j + 1] = atual;
  }

  if (quantidade % 2 == 1) return copia[quantidade / 2];
  return (copia[quantidade / 2 - 1] + copia[quantidade / 2]) / 2.0;
}

float leituraParaTensao(float leitura) {
  return leitura * TENSAO_REFERENCIA / RESOLUCAO_ADC;
}

// Calibração linear de dois pontos
void calcularCalibracaoPh() {
  inclinacaoPh = (PH_PONTO_2 - PH_PONTO_1) / (TENSAO_PH_PONTO_2 - TENSAO_PH_PONTO_1);
  interceptoPh = PH_PONTO_1 - inclinacaoPh * TENSAO_PH_PONTO_1;
}

float calcularPh(float tensao) {
  return inclinacaoPh * tensao + interceptoPh;
}

// Converte a tensão do sensor TDS em condutividade elétrica (µS/cm),
// com compensação de temperatura para 25 °C.
float calcularCondutividade(float tensao) {
  float coeficiente = 1.0 + 0.02 * (TEMPERATURA_AGUA - 25.0);
  float v = tensao / coeficiente;
  return (133.42 * v * v * v) - (255.86 * v * v) + (857.39 * v);
}

// Retorna um texto curto com o estado da solução nutritiva.
const char *avaliarSolucao(float ph, float tds) {
  if (ph < PH_MINIMO)   return "pH BAIXO";
  if (ph > PH_MAXIMO)   return "pH ALTO";
  if (tds < TDS_MINIMO) return "NUTRIENTE BAIXO";
  if (tds > TDS_MAXIMO) return "NUTRIENTE ALTO";
  return "SOLUCAO OK";
}

#if USAR_LCD
void mostrarNoLcd(float ph, float tds, const char *status) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("pH ");
  lcd.print(ph, 1);
  lcd.print(" TDS ");
  lcd.print((int)tds);
  lcd.setCursor(0, 1);
  lcd.print(status);
}
#endif

// -------------------------------------------------------------
//  Programa principal
// -------------------------------------------------------------
void setup() {
  Serial.begin(115200);

#if USAR_LCD
  lcd.init();
  lcd.backlight();
#endif

  if (TENSAO_PH_PONTO_1 == TENSAO_PH_PONTO_2) {
    Serial.println(F("ERRO: as tensoes de calibracao do pH sao iguais. Revise o config.h."));
#if USAR_LCD
    lcd.print("Erro calibracao");
#endif
    while (true) {}
  }
  calcularCalibracaoPh();

#if USAR_LCD
  lcd.print("Hidroponia");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");
#endif
  Serial.println(F("tempo_ms,tensao_ph,ph,ec_us_cm,tds_ppm,status"));
}

void loop() {
  unsigned long agora = millis();

  // Coleta uma amostra de cada sensor a cada INTERVALO_AMOSTRA
  if (agora - ultimaAmostra >= INTERVALO_AMOSTRA) {
    ultimaAmostra = agora;
    amostrasPh[indiceAmostra] = analogRead(PINO_PH);
    amostrasTds[indiceAmostra] = analogRead(PINO_TDS);
    indiceAmostra++;
    if (indiceAmostra >= NUM_AMOSTRAS) {
      indiceAmostra = 0;
      bufferCheio = true;
    }
  }

  // Só calcula quando já há amostras suficientes para filtrar
  if (bufferCheio && agora - ultimaExibicao >= INTERVALO_EXIBICAO) {
    ultimaExibicao = agora;

    float tensaoPh  = leituraParaTensao(mediana(amostrasPh, NUM_AMOSTRAS));
    float tensaoTds = leituraParaTensao(mediana(amostrasTds, NUM_AMOSTRAS));
    float ph  = calcularPh(tensaoPh);
    float ec  = calcularCondutividade(tensaoTds);
    float tds = ec * FATOR_TDS;
    const char *status = avaliarSolucao(ph, tds);

#if USAR_LCD
    mostrarNoLcd(ph, tds, status);
#endif

    // Serial em CSV (pode ser salvo em planilha ou enviado a um painel)
    Serial.print(agora);       Serial.print(',');
    Serial.print(tensaoPh, 3); Serial.print(',');
    Serial.print(ph, 2);       Serial.print(',');
    Serial.print(ec, 0);       Serial.print(',');
    Serial.print(tds, 0);      Serial.print(',');
    Serial.println(status);
  }
}
