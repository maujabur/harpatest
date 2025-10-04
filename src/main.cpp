#include <Arduino.h>

// NOTE: This sketch file is for use with Arduino Leonardo 
// VERSION: V2.6 - Expandido para 6 sensores - Escala musical completa
//--------------------------------------------------------------------

#include <Wire.h>
#include <VL53L0X.h>
#include <Keyboard.h>

// TEMPO DE LEITURA DOS SENSOR
bool measureTime = false;
bool debugMode = false;





// EXPANDIDO: Configuração para quantidade de sensores
const uint8_t QT_SENSOR = 9;






// Configurações do sistema
const int MAX_DIST = 2000;        // Distância máxima do sensor (mm)
const int TRIGGER_DIST = 1700;    // Distância para trigger (mm)
const int READ_INTERVAL = 25;     // Intervalo de leitura (ms)
const int DEBOUNCE_TIME = 50;     // Tempo de debounce (ms)


VL53L0X sensor[QT_SENSOR];
int dist[QT_SENSOR];
unsigned long lastTriggerTime[] = {0,0,0,0,0,0,0,0,0,0,0,0}; // Para debouncing

// Controle de estado para teclas pressionadas
bool keyPressed[] = {false,false,false,false,false,false,false,false,false,false,false,false};

// EXPANDIDO: Mapeamento musical completo (6 notas)
const char sensorKeys[] = {'a', 'w', 's', 'e', 'd', 'f', 't', 'g', 'y', 'h', 'u', 'j'}; // Dó, Ré, Mi, Fá, Sol, Lá, Si, Do, Re, Mi, Fa, Sol

// EXPANDIDO: Pinos para 6 sensores (evitando pino 13)
const uint8_t SELECT_PIN[] = {4,5,6,7,8,9,10,11,12,13,A0,A1};
const uint8_t ADDRESS0 = 1;

// Function prototypes
void setup_dist();
void getSensor(uint8_t i);
void getAllSensors(); // vai chamar getSensor para todos os sensores
void checkSensorTrigger(uint8_t i);
void checkAllTriggers();
void pressKey(uint8_t sensorIndex);
void releaseKey(uint8_t sensorIndex);
void debugSerial(String message);
void debugSerial(int message);
void debugSerial(const char* message);

void setup() {
  // Inicializar comunicação serial para debug
  Serial.begin(9600);
  delay(1000); // Dar tempo para estabilizar
  
  Serial.println("=== HARPA LASER V2.7a - rumo a 12 sensores - ESCALA COMPLETA ===");
  Serial.println("Iniciando sistema com "+String(QT_SENSOR)+" sensores...");
  
  // Inicializar teclado
  Keyboard.begin();
  
  // Reset completo de todas as teclas
  Keyboard.releaseAll();
  
  // Configurar sistema de sensores
  setup_dist();

  delay(200);

  while(!Serial);
  
  Serial.println("Harpa Laser V2.6 - "+String(QT_SENSOR)+" Sensores Inicializados");

  
  // Reset inicial de todos os estados
  for (uint8_t i = 0; i < QT_SENSOR; i++) {
    keyPressed[i] = false;
    lastTriggerTime[i] = 0;
    dist[i] = MAX_DIST; // Inicializar com distância máxima
  }
  
  Serial.println("♪♫ Sistema musical completo inicializado! ♫♪");
  Serial.println("Acordes disponíveis: C major, F major, G major...");
  delay(2000);
}

void loop() {
  getAllSensors();

  checkAllTriggers();

  delay(READ_INTERVAL);
}

void getAllSensors() {
    // vamos medir o tempo de leitura dos sensores
      unsigned long startTime = millis();

  for (uint8_t i = 0; i < QT_SENSOR; i++) {
    getSensor(i);
  }

    if (measureTime) {
      unsigned long endTime = millis();
      Serial.print("Tempo de leitura dos sensores: ");
      Serial.println(endTime - startTime);
    }
}

void setup_dist() {
  Wire.begin();
  
  Serial.println("Configurando "+String(QT_SENSOR)+" sensores I2C...");

  // Configurar pinos de seleção para 6 sensores
  for (uint8_t i = 0; i < QT_SENSOR; i++) {
    pinMode(SELECT_PIN[i], OUTPUT);
    digitalWrite(SELECT_PIN[i], LOW);
    Serial.print("Pino ");
    Serial.print(SELECT_PIN[i]);
    Serial.println(" configurado como OUTPUT");
    }

  delay(500);

  // Inicializar sensores com endereços únicos
  for (uint8_t i = 0; i < QT_SENSOR; i++) {
    Serial.print("Inicializando Sensor ");
    Serial.print(i + 1);
    Serial.print(" (Pino ");
    Serial.print(SELECT_PIN[i]);
    Serial.print(")...");
    
    digitalWrite(SELECT_PIN[i], HIGH);
    delay(150);
    
    if (sensor[i].init(true)) {
      delay(100);

      // free runn
      sensor[i].startContinuous();
      delay(100);
      // sensor[i].stopContinuous();
      // delay(100);

      sensor[i].setAddress(ADDRESS0 + i);
      sensor[i].setTimeout(500);
      
      Serial.print(" ✓ OK - Endereço I2C: 0x");
      Serial.print(ADDRESS0 + i, HEX);
      Serial.print(" - Tecla: '");
      Serial.print(sensorKeys[i]);
      Serial.println("'");
    } else {
      Serial.println(" ✗ FALHA na inicialização!");
    }
  }
  
  Serial.println("Setup dos "+String(QT_SENSOR)+" sensores concluído!");
}

void getSensor(uint8_t i) {
  int temp;

  // free running
  temp = sensor[i].readRangeContinuousMillimeters();
  // temp = sensor[i].readRangeSingleMillimeters();

  
  // Verificar timeout
  if (sensor[i].timeoutOccurred()) {
    temp = MAX_DIST;
    return;
  }

  // Verificar leitura válida
  if (temp < 10) {
    temp = MAX_DIST;
  }

  temp = min(temp, MAX_DIST);
  dist[i] = temp;
}

void checkSensorTrigger(uint8_t i) {
  // Verificar se o sensor está dentro da distância de trigger
  bool currentlyInRange = (dist[i] < TRIGGER_DIST);
  unsigned long currentTime = millis();
  
  // Sistema de debouncing para evitar oscilações
  if (currentTime - lastTriggerTime[i] < DEBOUNCE_TIME) {
    return; // Ignorar mudanças muito rápidas
  }
  
  // Se acabou de entrar no range e a tecla não está pressionada
  if (currentlyInRange && !keyPressed[i]) {
    keyPressed[i] = true;
    pressKey(i);
    lastTriggerTime[i] = currentTime;
    debugSerial("♪ Sensor ");
    debugSerial(i + 1);
    debugSerial(" - Nota: ");
    debugSerial(sensorKeys[i]);
    debugSerial(" (");
    debugSerial(dist[i]);
    debugSerial("mm)");
  }
  // Se saiu do range e a tecla está pressionada
  else if (!currentlyInRange && keyPressed[i]) {
    keyPressed[i] = false;
    releaseKey(i);
    lastTriggerTime[i] = currentTime;
    debugSerial("♫ Sensor ");
    debugSerial(i + 1);
    debugSerial(" - Nota liberada: ");
    debugSerial(sensorKeys[i]);
  }
}

void checkAllTriggers() {
  for (uint8_t i = 0; i < QT_SENSOR; i++) {
    checkSensorTrigger(i);
  }
}

void pressKey(uint8_t sensorIndex) {
  if (sensorIndex < QT_SENSOR) {
    Keyboard.press(sensorKeys[sensorIndex]);
  }
}

void releaseKey(uint8_t sensorIndex) {
  if (sensorIndex < QT_SENSOR) {
    Keyboard.release(sensorKeys[sensorIndex]);
  }
}

void debugSerial(String message) {
  if (debugMode) {
    Serial.println(message);
  }
}

void debugSerial(int message) {
  if (debugMode) {
    Serial.println(message);
  }
}

void debugSerial(const char* message) {
  if (debugMode) {
    Serial.println(message);
  }
}