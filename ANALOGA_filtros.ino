/*
====================================================
 ESP32 + MAX9814 + FFT + 3 MOTORES HÁPTICOS
====================================================

MAX9814:
VDD -> 3.3V
GND -> GND
OUT -> GPIO34

Motores:
GPIO18 -> Motor 1
GPIO19 -> Motor 2
GPIO21 -> Motor 3

Detecta:

DO  = 262 Hz
MI  = 330 Hz
SOL = 392 Hz

====================================================
*/

#include <arduinoFFT.h>

#define SAMPLES 512
#define SAMPLING_FREQUENCY 4000

#define MIC_PIN 34

// Motores
#define MOTOR1 18
#define MOTOR2 19
#define MOTOR3 21

double vReal[SAMPLES];
double vImag[SAMPLES];

ArduinoFFT<double> FFT = ArduinoFFT<double>(
  vReal,
  vImag,
  SAMPLES,
  SAMPLING_FREQUENCY
);

unsigned int sampling_period_us;
unsigned long microseconds;

void setup() {

  Serial.begin(115200);

  pinMode(MOTOR1, OUTPUT);
  pinMode(MOTOR2, OUTPUT);
  pinMode(MOTOR3, OUTPUT);

  sampling_period_us =
    round(1000000 * (1.0 / SAMPLING_FREQUENCY));

  Serial.println("Sistema iniciado");
}

void loop() {

  /*
  ====================================
   TOMAR MUESTRAS DEL MICRÓFONO
  ====================================
  */

  for (int i = 0; i < SAMPLES; i++) {

    microseconds = micros();

    int adc = analogRead(MIC_PIN);

    // centrar señal
    vReal[i] = adc - 2048;

    vImag[i] = 0;

    while (micros() <
           (microseconds + sampling_period_us)) {
    }
  }

  /*
  ====================================
   FFT
  ====================================
  */

  FFT.windowing(
    FFTWindow::Hamming,
    FFTDirection::Forward
  );

  FFT.compute(
    FFTDirection::Forward
  );

  FFT.complexToMagnitude();

  double peak = FFT.majorPeak();

  Serial.print("Frecuencia detectada: ");

  Serial.println(peak);

  /*
  ====================================
   APAGAR TODOS LOS MOTORES
  ====================================
  */

  digitalWrite(MOTOR1, LOW);
  digitalWrite(MOTOR2, LOW);
  digitalWrite(MOTOR3, LOW);

  /*
  ====================================
   DETECCIÓN DE NOTAS
  ====================================
  */

  // DO
  if (peak > 250 && peak < 275) {

    Serial.println("DO");

    patronDO();
  }

  // MI
  else if (peak > 315 && peak < 345) {

    Serial.println("MI");

    patronMI();
  }

  // SOL
  else if (peak > 375 && peak < 410) {

    Serial.println("SOL");

    patronSOL();
  }

  delay(50);
}

/*
====================================================
 PATRONES HÁPTICOS
====================================================
*/

// DO -> vibración corta
void patronDO() {

  vibrarTodos(120);

  delay(200);
}

// MI -> doble vibración
void patronMI() {

  vibrarTodos(100);

  delay(100);

  vibrarTodos(100);

  delay(200);
}

// SOL -> vibración larga
void patronSOL() {

  vibrarTodos(500);

  delay(200);
}

/*
====================================================
 FUNCIÓN GENERAL
====================================================
*/

void vibrarTodos(int tiempo) {

  digitalWrite(MOTOR1, HIGH);
  digitalWrite(MOTOR2, HIGH);
  digitalWrite(MOTOR3, HIGH);

  delay(tiempo);

  digitalWrite(MOTOR1, LOW);
  digitalWrite(MOTOR2, LOW);
  digitalWrite(MOTOR3, LOW);
}