# Integración para Alarma X-28 con ESPHome

Este proyecto permite controlar una alarma casera X-28 con protocolo MPX desde la interfaz
de HomeAssistant.

De momento permite:

- Activar/desactivar alarma
- Pasar modo estoy/me voy
- Disparar alarma (Pánico)

Si bien es controlable desde la GUI de HA, lo interesante es que ahora podemos hacer
automatizaciones con nuestra alarma. Incluso hacer que se dispare cuando algun sensor
de HA detecta algo.

## Estado del proyecto

Esta es una versión inicial y tiene una funcionalidad minima. Algunas ideas pendientes:

- Monitoreo de estado de zonas/ alarma lista
- Monitoreo de estado de alarma disparada via MPX (se puede hacer por GPIO, pero seria
  mas limpio hacerlo por MPX)
- Parametrizacion de configuraciones

## Hardware requerido

El proyecto es solo compatible con ESP32. Con ESP8266, al llamar a `attachInterrupt`, se
cuelga y se reinicia el ESP.

Para conectar a la alarma se necesita basicamente un level shifter y un driver.

![Alt text](circuito.png?raw=true "Circuito")

## Como utilizar

### Instalación

Este componente es un componente externo de ESPHome. Para usarlo, debes referenciarlo en tu archivo YAML:

```yaml
external_components:
  - source:
      type: git
      url: https://github.com/tom-cor/esphome-x28-rewrite
      ref: main  # o especifica un tag/commit específico
    components: [x28]
    refresh: 1d  # actualiza el componente cada día

# Para desarrollo local, usa en su lugar:
# external_components:
#   - source:
#       type: local
#       path: components

x28:

button:
  - platform: x28
    name: "Alarma Pánico"
    id: panic_button

switch:
  - platform: x28
    type: activada
    name: "Alarma Activada"
    id: x28_activada

  - platform: x28
    type: estoy
    name: "Estoy"
    id: x28_estoy
```

### Configuración

1. Ajustar codigo de activar/desactivar alarma, ver función `void activar(bool activada)` 
   en `components/x28/mpx_controller.cpp`, allí están los códigos de fábrica 1251/1254
2. Programar el ESP32 con el yaml de ESPHome
3. Agregar a Home Assistant
4. También se puede ver en la web en http://ip-del-nodo:80
