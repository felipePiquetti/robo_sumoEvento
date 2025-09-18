// ===== Motores =====
int in1 = 11; // motor direito
int in2 = 10;
int in3 = 9;  // motor esquerdo
int in4 = 8;

// ===== Sensor ultrassônico =====
int trigPin = 4;
int echoPin = 5;



void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
  delay(3000);
}

void loop() {
  long dist = medeDistancia();
  Serial.println(dist);

  if (dist > 0 && dist < 50) {
    // vai pra frente
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  } else {
    // gira com uma roda parada
    digitalWrite(in1, LOW);   // roda direita parada
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);   // roda esquerda pra frente
    digitalWrite(in4, HIGH);
  }
}

// ===== Função para medir distância confiável =====
long medeDistancia() {
  // dispara o trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // espera o echo, com timeout de 38ms (cerca de 6,5 metros)
  unsigned long duracao = pulseIn(echoPin, HIGH, 38000UL);

  if (duracao == 0) return -1; // leitura inválida
  long cm = duracao * 0.034 / 2;

  // limita valores absurdos
  if (cm > 400) return -1;
  if (cm < 0) return -1;

  return cm;
}
