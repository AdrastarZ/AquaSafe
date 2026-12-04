const int TURBIDITY_PIN = 4;

// Factor 2.0 para el divisor (la normalización con V_CLEAN_WATER absorbe tolerancias)
const float DIVIDER_FACTOR = 2.0;

// Punto inicial según tu lectura actual en aire (reemplázalo por tu V_Sensor en agua limpia)
const float V_CLEAN_WATER = 3.23;

double calc_NTU(double volt);
double NTU = 0.0;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);       // ADC a 12 bits (0 - 4095)
  analogSetAttenuation(ADC_11db); // Rango completo hasta ~3.3 V
}

void loop() {
  unsigned long sum_mv = 0;
  for (int i = 0; i < 10; i++) {
    sum_mv += analogReadMilliVolts(TURBIDITY_PIN);
    delay(10);
  }

  float volt_esp32 = (sum_mv / 10.0) / 1000.0;
  float volt_sensor = volt_esp32 * DIVIDER_FACTOR;

  NTU = calc_NTU(volt_sensor);

  Serial.print("V_ESP32: ");
  Serial.print(volt_esp32, 2);
  Serial.print(" V | V_Sensor: ");
  Serial.print(volt_sensor, 2);
  Serial.print(" V | NTU: ");
  Serial.println(NTU, 2);

  delay(250);
}

double calc_NTU(double volt) {
  double v_norm = volt * (4.20 / V_CLEAN_WATER);

  if (v_norm >= 4.20) {
    return 0.0;
  }
  if (v_norm < 2.56) {
    return 3000.0;
  }

  double NTU_val = -(1120.4 * v_norm * v_norm) + (5742.3 * v_norm) - 4352.9;

  if (NTU_val < 0.0) return 0.0;
  if (NTU_val > 3000.0) return 3000.0; // Evita picos de 3004.74 en el vértice
  return NTU_val;
}