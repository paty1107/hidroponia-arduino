# 🥬 Hidroponia de Alface com Arduino e Impressão 3D

Sistema de cultivo hidropônico de **alface crespa** para **casas e apartamentos**, com estrutura em canos de PVC, peças impressas em 3D e monitoramento da solução nutritiva por **Arduino**.

Projeto de **Iniciação Científica** da linha de pesquisa **Automação Agrícola**, do curso de Engenharia de Computação da **Unijorge** (2024–2025). Foi apresentado no **XVI Simpósio de Iniciação Científica da Unijorge (SIUNI)**.

![Estrutura do sistema em canos de PVC](docs/imagens/estrutura-pvc.jpg)

---

## 📌 Sobre o projeto

Produzir alimentos em espaços urbanos pequenos esbarra na falta de espaço, e os sistemas hidropônicos vendidos prontos são caros. A proposta deste projeto é um sistema **acessível e compacto**, que permite ao usuário **monitorar e controlar** a horta hidropônica de forma simples.

Na hidroponia a terra é substituída por uma solução de água com nutrientes, o que reduz o uso de recursos e permite reaproveitar a água. Por isso, o projeto acompanha as variáveis que mais influenciam o crescimento da alface, principalmente o **pH** e a **condutividade elétrica (EC)** da solução.

### Funcionalidades do firmware

- 📟 Leitura do **pH** da solução com calibração de dois pontos
- 💧 Leitura da **condutividade elétrica (EC)** e do **TDS** (ppm), com compensação de temperatura
- 🧹 **Filtro de mediana** sobre 30 amostras por sensor, para reduzir o ruído
- ⚠️ **Alertas** quando o pH ou o nível de nutrientes sai da faixa ideal da alface
- 📈 Saída dos dados em **CSV pela Serial**, pronta para planilhas, gráficos ou um painel
- 🖥️ Display **LCD 16x2 I2C** opcional

---

## 🌱 Variáveis monitoradas

Faixas ideais para alface crespa levantadas na revisão bibliográfica:

| Variável | Faixa ideal | No firmware |
|---|---|---|
| pH da solução nutritiva | 5,5 a 6,5 | ✅ monitorado |
| Condutividade elétrica (EC) | 0,75 a 1,5 dS/m (≈ 375 a 750 ppm de TDS) | ✅ monitorado |
| Temperatura da solução | 25 °C a 28 °C | ⚙️ valor fixo, sensor previsto |
| Oxigênio dissolvido | no mínimo 4 ppm | 🔭 trabalho futuro |
| Espaçamento entre mudas | no mínimo 25 cm | 📐 aplicado na estrutura |

---

## 🛠️ Tecnologias e componentes

| Categoria | Itens |
|---|---|
| Microcontrolador | Arduino Uno R3 |
| Sensores | Módulo de pH com sonda BNC · Sensor TDS analógico (DFRobot Gravity SEN0244 ou compatível) |
| Estrutura | Canos e conexões de PVC · Peças impressas em 3D · Espuma fenólica para as mudas |
| Hidráulica | Bomba de água para recirculação da solução |
| Interface | Monitor Serial · Display LCD 16x2 I2C (opcional) |
| Software | C++ (Arduino IDE) · bibliotecas `Wire` e `LiquidCrystal_I2C` |

---

## 🧪 Testes dos sensores

Cada sensor foi testado separadamente antes da integração.

| Sensor de pH | Sensor TDS |
|---|---|
| ![Teste do sensor de pH](docs/imagens/teste-ph.jpg) | ![Teste do sensor TDS](docs/imagens/teste-tds.jpg) |
| ![Leituras do pH no Monitor Serial](docs/imagens/leitura-ph-serial.jpg) | ![Leituras do TDS no Monitor Serial](docs/imagens/leitura-tds-serial.jpg) |
| Sonda em amostra ácida (refrigerante). A tensão estabilizou em torno de 3,42 V; neste módulo, quanto mais ácida a amostra, maior a tensão. | Sonda em amostra de água. A leitura ficou estável em 1236 ppm. |

---

## 🔌 Ligações

| Componente | Pino do componente | Pino do Arduino |
|---|---|---|
| Módulo de pH | V+ | 5V |
| | G | GND |
| | Po | **A0** |
| Sensor TDS | VCC | 5V |
| | GND | GND |
| | A | **A1** |
| LCD I2C (opcional) | VCC / GND | 5V / GND |
| | SDA / SCL | A4 / A5 |

---

## 📁 Estrutura do repositório

```
hidroponia-arduino/
├── firmware/
│   └── hidroponia/
│       ├── hidroponia.ino   # Programa principal (versão integrada)
│       └── config.h         # Pinos, calibração e faixas ideais
├── hardware/
│   └── pecas-3d/            # Arquivos STL das peças impressas
├── docs/
│   └── imagens/             # Fotos da estrutura e dos testes
└── README.md
```

---

## 🚀 Como usar

1. Instale a **Arduino IDE**. Para usar o display, instale também a biblioteca **LiquidCrystal I2C** pelo Gerenciador de Bibliotecas; sem display, mude `USAR_LCD` para `0` no `config.h`.
2. Faça as ligações da tabela acima.
3. Abra `firmware/hidroponia/hidroponia.ino`.
4. **Calibre o sensor de pH** (veja abaixo) e ajuste o `config.h`.
5. Grave no Arduino e abra o **Monitor Serial a 115200 baud**.

### Calibração do pH

1. Mergulhe a sonda na solução-tampão de **pH 7**, espere cerca de 1 minuto e anote a tensão (coluna `tensao_ph`).
2. Lave a sonda com água deionizada, seque e repita com o tampão de **pH 4** (ou pH 10).
3. Preencha `TENSAO_PH_PONTO_1` e `TENSAO_PH_PONTO_2` no `config.h` e grave de novo.

O programa calcula a reta `pH = inclinação × tensão + intercepto` a partir desses dois pontos.

### Exemplo de saída serial

```
tempo_ms,tensao_ph,ph,ec_us_cm,tds_ppm,status
1200,2.612,6.42,1024,512,SOLUCAO OK
2200,2.615,6.40,1030,515,SOLUCAO OK
```

---

## 🔭 Próximos passos

- [ ] Sensor de temperatura à prova d'água (DS18B20) para compensação automática do TDS
- [ ] Controle da bomba e da iluminação por relé, com base nas leituras
- [ ] Migração para **ESP32**, com envio dos dados por Wi-Fi para um painel web em tempo real
- [ ] Monitoramento de oxigênio dissolvido

---

## 📚 Referências

- DA SILVA, Eliana Mara N. C. P. et al. Qualidade de alface crespa cultivada em sistema orgânico, convencional e hidropônico. *Horticultura Brasileira*, v. 29, p. 242-245, 2011.
- DA SILVA, Francivaldo Balbino et al. *Controle automatizado da água no cultivo hidropônico*. 2014.
- LIMA, Douglas Santos de et al. *Desenvolvimento de implementação de hidroponia automatizada*. 2023.
- UsinaInfo: [Utilizando Sensor de pH com Arduino: como calibrar e configurar](https://www.usinainfo.com.br/blog/sensor-de-ph-arduino-como-calibrar-e-configurar/)
- UsinaInfo: [Projeto Medidor de TDS Arduino para Condutividade da Água](https://www.usinainfo.com.br/blog/projeto-medidor-de-tds-arduino-para-condutividade-da-agua/)
- DFRobot: Gravity Analog TDS Sensor (SEN0244)

---

## 👥 Equipe

- **Patrícia da Silva Carvalho**: estudante de Engenharia de Computação · [LinkedIn](https://www.linkedin.com/in/patr%C3%ADcia-da-silva-carvalho-bba630220/) · [GitHub](https://github.com/paty1107)
- **Joaquim Bulhões**: estudante
- **Prof. Gilson Amorim Carvalho**: orientador
