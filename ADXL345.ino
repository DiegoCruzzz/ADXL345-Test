#include <Wire.h>

// Dirección I2C típica del ADXL345
#define ADXL345_ADDR 0x53  

// Registros importantes
#define REG_DATA_FORMAT 0x31
#define REG_POWER_CTL   0x2D
#define REG_DATAX0      0x32

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // -------- CONFIGURACIÓN DEL ADXL345 --------
  
  // 1. Poner en modo medición
  Wire.beginTransmission(ADXL345_ADDR);
  Wire.write(REG_POWER_CTL);
  Wire.write(0x08);   // Bit D3 = 1 → Measurement mode
  Wire.endTransmission();

  // 2. Configurar rango ±16g y modo full-resolution
  Wire.beginTransmission(ADXL345_ADDR);
  Wire.write(REG_DATA_FORMAT);
  Wire.write(0x0B);   // 0000 1011 → FULL_RES=1, RANGO=±16g
  Wire.endTransmission();

  Serial.println("ADXL345 inicializado en rango ±16g (full-resolution).");
}

void loop() {
  int16_t x, y, z;
  float ax, ay, az;

  // Leer 6 bytes (X, Y, Z - 16 bits cada uno)
  Wire.beginTransmission(ADXL345_ADDR);
  Wire.write(REG_DATAX0);
  Wire.endTransmission(false);
  Wire.requestFrom(ADXL345_ADDR, 6, true);

  x = Wire.read() | (Wire.read() << 8);
  y = Wire.read() | (Wire.read() << 8);
  z = Wire.read() | (Wire.read() << 8);

  // Escala: 4 mg/LSB en modo full-resolution
  ax = x * 0.004 * 9.81; // en m/s^2
  ay = y * 0.004 * 9.81;
  az = z * 0.004 * 9.81;

  // Imprimir resultados
  Serial.print("Aceleración X: "); Serial.print(ax); Serial.print(" m/s^2\t");
  Serial.print("Y: "); Serial.print(ay); Serial.print(" m/s^2\t");
  Serial.print("Z: "); Serial.print(az); Serial.println(" m/s^2");

  delay(100);
}