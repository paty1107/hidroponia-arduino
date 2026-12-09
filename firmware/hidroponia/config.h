// =============================================================
//  Configuração do sistema de hidroponia
//  Ajuste os valores deste arquivo antes de gravar no Arduino.
// =============================================================
#pragma once

// ---------- Pinos ----------
#define PINO_PH   A0   // Saída "Po" do módulo de pH
#define PINO_TDS  A1   // Saída "A" do módulo TDS

// ---------- Display LCD 16x2 com adaptador I2C (opcional) ----------
// Deixe 1 para usar o display, ou 0 para usar só o Monitor Serial.
#define USAR_LCD 1
#define LCD_ENDERECO 0x27   // Se o display não ligar, teste 0x3F
#define LCD_COLUNAS  16
#define LCD_LINHAS   2

// ---------- Conversor analógico-digital ----------
const float TENSAO_REFERENCIA = 5.0;    // Arduino Uno: 5 V
const float RESOLUCAO_ADC     = 1024.0; // 10 bits

// ---------- Calibração do sensor de pH ----------
// 1. Mergulhe a sonda na solução-tampão de pH 7, espere ~1 min
//    e anote a tensão mostrada no Monitor Serial.
// 2. Lave a sonda com água deionizada, seque e repita com o
//    segundo tampão (pH 4 ou pH 10).
// 3. Preencha as tensões abaixo.
const float PH_PONTO_1       = 7.0;
const float TENSAO_PH_PONTO_1 = 2.50;  // <-- tensão medida no pH 7
const float PH_PONTO_2       = 4.0;    // use 10.0 se calibrar com pH 10
const float TENSAO_PH_PONTO_2 = 3.05;  // <-- tensão medida no 2º tampão

// ---------- Sensor TDS ----------
// Sem sensor de temperatura, o cálculo assume a água a 25 °C
// (faixa ideal da solução para alface: 25 °C a 28 °C).
const float TEMPERATURA_AGUA = 25.0;   // °C
const float FATOR_TDS        = 0.5;    // TDS (ppm) = EC (µS/cm) x 0,5

// ---------- Faixas ideais para alface crespa ----------
// Valores levantados na revisão bibliográfica do projeto:
//   pH entre 5,5 e 6,5
//   EC entre 0,75 e 1,5 dS/m  ->  TDS entre 375 e 750 ppm (fator 0,5)
const float PH_MINIMO  = 5.5;
const float PH_MAXIMO  = 6.5;
const float TDS_MINIMO = 375.0;  // ppm
const float TDS_MAXIMO = 750.0;  // ppm

// ---------- Tempos (milissegundos) ----------
const unsigned long INTERVALO_AMOSTRA = 40;    // entre leituras do ADC
const unsigned long INTERVALO_EXIBICAO = 1000; // atualização do LCD/Serial

// ---------- Filtro ----------
#define NUM_AMOSTRAS 30   // amostras guardadas por sensor
