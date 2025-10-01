// Sistema de Detección con Servo Posicional y LED
// Sensor ultrasónico controla servo y LED

#include <Servo.h>

// Definición de pines
const int trigPin = 2;
const int echoPin = 3;
const int ledPin = 5;
const int servoPin = 4;

// Crear objeto servo
Servo miServo;

// Variables
int distancia;
bool objetoDetectado = false;
const int distanciaUmbral = 100; // 100 cm

// Posiciones del servo
const int posicionInicial = 0;   // 0 grados
const int posicionActivada = 90; // 90 grados

void setup() {
  // Configurar pines
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  
  // Adjuntar servo al pin
  miServo.attach(servoPin);
  
  // Inicializar comunicación serial
  Serial.begin(9600);
  
  // Posición inicial del servo
  miServo.write(posicionInicial);
  
  // Apagar LED inicialmente
  digitalWrite(ledPin, LOW);
  
  Serial.println("🚀 Sistema Iniciado - Tinkercad");
  Serial.println("📏 Sensor Ultrasónico + Servo Posicional + LED");
  Serial.println("🎯 Distancia umbral: 15cm");
  Serial.println("🔄 Servo: 0° (inicio) ↔ 90° (activado)");
  Serial.println("💡 LED: Apagado=Sin objeto | Encendido=Objeto detectado");
}

void loop() {
  // Medir distancia con sensor ultrasónico
  distancia = medirDistancia();
  
  // Mostrar distancia en monitor serial
  Serial.print("📐 Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");
  
  // Verificar si hay objeto dentro del rango (15cm o menos)
  if (distancia <= distanciaUmbral && distancia > 0) {
    // OBJETO DETECTADO
    if (!objetoDetectado) {
      Serial.println("🎯 OBJETO DETECTADO!");
      Serial.println("➡️ Moviendo servo a 90°");
      Serial.println("💡 LED ENCENDIDO");
    }
    activarSistema();
    objetoDetectado = true;
    
  } else {
    // NO HAY OBJETO
    if (objetoDetectado) {
      Serial.println("❌ OBJETO REMOVIDO");
      Serial.println("↩️ Moviendo servo a 0°");
      Serial.println("💡 LED APAGADO");
    }
    desactivarSistema();
    objetoDetectado = false;
  }
  
  delay(100); // Pequeña pausa entre lecturas
}

// Función para medir distancia con sensor ultrasónico
int medirDistancia() {
  // Limpiar el trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  // Activar el trigger por 10 microsegundos
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Leer el tiempo de eco
  long duracion = pulseIn(echoPin, HIGH);
  
  // Calcular distancia en cm
  int distanciaCalculada = duracion * 0.0343 / 2;
  
  return distanciaCalculada;
}

// Función para activar el sistema (objeto detectado)
void activarSistema() {
  // Encender LED
  digitalWrite(ledPin, HIGH);
  
  // Mover servo a posición activada (90°)
  miServo.write(posicionActivada);
}

// Función para desactivar el sistema (no hay objeto)
void desactivarSistema() {
  // Apagar LED
  digitalWrite(ledPin, LOW);
  
  // Mover servo a posición inicial (0°)
  miServo.write(posicionInicial);
}