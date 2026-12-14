# Detector de Aplausos y Monitor de Sonido con ESP32 y KY-037

Proyecto práctico e introductorio para **ESP32** que combina la lectura analógica y digital de un módulo sensor de sonido **KY-037**, la activación visual mediante el **LED integrado** de la placa y un **servidor web local vía Wi-Fi** que registra y muestra los datos únicamente cuando se detecta un evento de sonido por encima del umbral configurado.

---

## Descripción del funcionamiento

El sistema opera de manera progresiva y no bloqueante (usando `millis()`):
1. **Lectura continua:** El ESP32 lee el nivel de sonido ambiental a través de la salida analógica (`AO`) del módulo KY-037 (resolución de 12 bits: `0` a `4095`) y el estado del comparador digital (`DO`).
2. **Detección por umbral:** Cuando el nivel analógico (`AO`) supera el límite definido (`umbralSonido`), el ESP32 enciende su **LED integrado** (`GPIO 2`) durante `400 ms`.
3. **Captura y reporte por Wi-Fi:** Únicamente en el instante en que se activa el LED por un sonido detectado, el sistema actualiza las variables de captura (`nivelCapturado`, `digitalCapturado` y `totalEventos`), imprime el evento en el Monitor Serie y deja disponible la información en una página web local alojada en el propio ESP32.

---

## Hardware necesario

* **Placa de desarrollo ESP32** (ej. ESP32 DevKit V1 / WROOM-32).
* **Módulo sensor de sonido KY-037** (micrófono condensador electret + comparador LM393 + potenciómetro de ajuste).
* **4 cables jumper** (hembra-hembra o macho-hembra según protoboard).
* **Cable USB** de datos para programar y alimentar el ESP32.

---

## Diagrama de conexiones

| Pin del KY-037 | Pin en el ESP32 | Tipo de señal | Descripción |
| :--- | :--- | :--- | :--- |
| **`AO`** | **`GPIO 34`** | Entrada Analógica (ADC1) | Entrega voltaje proporcional a la intensidad del sonido. |
| **`G`** | **`GND`** | Tierra | Referencia común de tierra. |
| **`+`** | **`3V3`** | Alimentación (`3.3 V`) | Voltaje de operación seguro para la lógica del ESP32. |
| **`DO`** | **`GPIO 27`** | Entrada Digital | Estado `0` o `1` según el umbral del potenciómetro azul. |
| *(LED interno)* | **`GPIO 2`** | Salida Digital | LED integrado en la placa; enciende al detectar un aplauso. |

> [!IMPORTANT]
> Se utiliza **`GPIO 34`** porque pertenece al bloque **ADC1** del ESP32. Los pines del bloque **ADC2** presentan conflictos cuando el módulo Wi-Fi está encendido, mientras que ADC1 funciona sin restricciones junto con Wi-Fi.

> [!WARNING]
> Los pines GPIO del ESP32 trabajan a **3.3 V**. Alimenta el módulo KY-037 desde el pin `3V3` de la placa para evitar señales de `5 V` en los pines de entrada.

---

## Requisitos de software

1. **Arduino IDE** (v1.8.x o v2.x).
2. Soporte de placas **esp32 by Espressif Systems** instalado desde el *Gestor de Tarjetas*.
3. Drivers USB-Serial (**CP210x** o **CH340**, según el chip de tu placa ESP32).
4. Librerías incluidas por defecto en el core de ESP32:
   * `WiFi.h`
   * `WebServer.h`

---

## Instalación y uso

### 1. Configurar credenciales Wi-Fi
Abre el archivo `.ino` y modifica las siguientes líneas con los datos de tu red local (debe ser banda **2.4 GHz**, ya que el ESP32 clásico no detecta redes de 5 GHz):

```cpp
const char* ssid = "NOMBRE_DE_TU_WIFI";
const char* password = "CONTRASEÑA_DEL_WIFI";
```

### 2. Calibrar sensibilidad (opcional)
* **Por software:** Ajusta la variable `umbralSonido` (por defecto `1600`) según el ruido ambiental del lugar. En reposo el valor base suele rondar entre `700` y `1050`; un aplauso cercano supera fácilmente los `1600`.
* **Por hardware (`DO`):** Gira suavemente el tornillo del potenciómetro azul en el KY-037 hasta encontrar el punto donde el LED del comparador reacciona solo ante sonidos fuertes.

### 3. Cargar el código y conectar
1. Selecciona tu placa ESP32 y el puerto `COM` en Arduino IDE.
2. Sube el código (si se queda en `Connecting........`, mantén presionado el botón **BOOT** de la placa unos segundos).
3. Abre el **Monitor Serie** a **`115200` baudios**.
4. Espera el mensaje de conexión exitosa y copia la dirección IP asignada:
   ```text
   Conectando a Wi-Fi....
   Conectado!
   IP del ESP32: [http://192.168.1.50](http://192.168.1.50)
   ```
5. Desde un celular o computadora conectados a la **misma red Wi-Fi**, abre esa URL en el navegador y aplaude cerca del sensor para ver cómo enciende el LED y se actualiza el registro.

---

## Estructura sugerida del repositorio

```text
├── esp32_ky037_wifi/
│   └── esp32_ky037_wifi.ino   # Código fuente completo (sensor + LED + servidor web)
└── README.md                  # Documentación del proyecto
```

---

## Posibles mejoras futuras

* Actualizar los datos en la página web mediante `fetch()` / JSON asíncrono en lugar de recargar la página completa con `<meta http-equiv='refresh'>`.
* Agregar marca de tiempo (NTP) para registrar la hora exacta de cada evento de sonido.
* Enviar alertas remotas mediante MQTT o notificaciones webhook.

---

## Licencia

Este proyecto se distribuye con fines educativos y de aprendizaje. Puedes modificarlo y adaptarlo libremente.
