# 🎵 Harpa Laser V2.6 - Escala Musical Completa

Um projeto Arduino inovador que transforma sensores de distância em um instrumento musical virtual, permitindo tocar uma escala musical completa através de gestos no ar.

## 🌟 Características

- **6 Sensores VL53L0X** para detecção de distância precisa
- **Escala musical completa** (Dó, Ré, Mi, Fá, Sol, Lá)
- **Interface de teclado virtual** - funciona como um teclado USB
- **Sistema de debouncing** para evitar oscilações
- **Monitoramento serial** para debug e visualização
- **Compatível com Arduino Leonardo**

## 🎼 Mapeamento Musical

| Sensor | Pino | Tecla | Nota Musical |
|--------|------|-------|--------------|
| 1      | 8    | 'a'   | Dó (C)       |
| 2      | 9    | 's'   | Ré (D)       |
| 3      | 10   | 'd'   | Mi (E)       |
| 4      | 11   | 'f'   | Fá (F)       |
| 5      | 12   | 'g'   | Sol (G)      |
| 6      | A0   | 'h'   | Lá (A)       |

## 🔧 Especificações Técnicas

- **Microcontrolador**: Arduino Leonardo
- **Sensores**: 6x VL53L0X (Time-of-Flight)
- **Distância de trigger**: 1700mm
- **Distância máxima**: 2000mm
- **Intervalo de leitura**: 25ms
- **Tempo de debounce**: 50ms
- **Comunicação**: I2C + USB HID

## 📋 Componentes Necessários

- 1x Arduino Leonardo
- 6x Sensores VL53L0X
- 6x Resistores (para pull-up I2C)
- Jumpers e protoboard
- Fonte de alimentação 5V

## 🚀 Instalação

### Pré-requisitos

- [PlatformIO](https://platformio.org/) instalado
- Arduino IDE (opcional)

### Configuração

1. Clone o repositório:
```bash
git clone https://github.com/seu-usuario/harpatest.git
cd harpatest
```

2. Instale as dependências:
```bash
pio lib install
```

3. Conecte os sensores conforme o esquema de pinos

4. Compile e faça upload:
```bash
pio run --target upload
```

## 🔌 Esquema de Conexões

```
Arduino Leonardo    VL53L0X Sensors
├─ 5V              → VCC (todos os sensores)
├─ GND             → GND (todos os sensores)
├─ A4 (SDA)        → SDA (todos os sensores)
├─ A5 (SCL)        → SCL (todos os sensores)
├─ Pin 8           → XSHUT Sensor 1
├─ Pin 9           → XSHUT Sensor 2
├─ Pin 10          → XSHUT Sensor 3
├─ Pin 11          → XSHUT Sensor 4
├─ Pin 12          → XSHUT Sensor 5
└─ Pin A0          → XSHUT Sensor 6
```

## 🎮 Como Usar

1. **Inicialização**: Conecte o Arduino Leonardo via USB
2. **Calibração**: O sistema inicializa automaticamente os 6 sensores
3. **Tocar**: Aproxime sua mão ou objeto dos sensores para tocar as notas
4. **Monitoramento**: Abra o Serial Monitor (9600 baud) para ver as leituras

## 🎵 Acordes Disponíveis

Com os 6 sensores, você pode tocar:
- **C Major**: C-E-G (sensores 1, 3, 5)
- **F Major**: F-A-C (sensores 4, 6, 1)
- **G Major**: G-B-D (sensores 5, 2, 4)
- E muitas outras combinações!

## 🔧 Configurações Avançadas

Você pode ajustar os seguintes parâmetros no código:

```cpp
const int MAX_DIST = 2000;        // Distância máxima (mm)
const int TRIGGER_DIST = 1700;    // Distância de trigger (mm)
const int READ_INTERVAL = 25;     // Intervalo de leitura (ms)
const int DEBOUNCE_TIME = 50;     // Tempo de debounce (ms)
```

## 🐛 Solução de Problemas

### Sensor não inicializa
- Verifique as conexões I2C
- Confirme se os pinos XSHUT estão corretos
- Verifique a alimentação 5V

### Teclas não funcionam
- Abra o Serial Monitor para debug
- Verifique se o Arduino Leonardo está reconhecido como teclado
- Teste a distância de trigger

### Leituras instáveis
- Ajuste o `DEBOUNCE_TIME`
- Verifique a iluminação ambiente
- Confirme se os sensores estão fixos

## 📊 Monitoramento Serial

O sistema fornece informações detalhadas via Serial Monitor:

```
=== HARPA LASER V2.6 - ESCALA COMPLETA ===
Iniciando sistema com 6 sensores...
♪ Sensor 1 - Nota: a (1200mm)
♫ Sensor 1 - Nota liberada: a
```

## 🤝 Contribuições

Contribuições são bem-vindas! Sinta-se à vontade para:

- Reportar bugs
- Sugerir melhorias
- Adicionar novos recursos
- Melhorar a documentação

## 📄 Licença

Este projeto está sob a licença MIT. Veja o arquivo `LICENSE` para mais detalhes.

## 👨‍💻 Autor

Desenvolvido com ❤️ para a comunidade maker e entusiastas de música eletrônica.

## 🔗 Links Úteis

- [Documentação VL53L0X](https://www.st.com/en/imaging-and-photonics-solutions/vl53l0x.html)
- [Arduino Leonardo](https://www.arduino.cc/en/Main/Arduino_BoardLeonardo)
- [PlatformIO](https://platformio.org/)

---

**Versão**: 2.6  
**Última atualização**: 2024  
**Status**: ✅ Funcional
