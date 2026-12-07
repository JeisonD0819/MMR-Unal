# MMR-Unal
Implementation of Mobile Manipulator Robot

![Foto o render del prototipo](fotos/MMR.jpeg)

<!-- Opcional: GIF corto del pick and place, por ejemplo:
![Pick and place](fotos/pick_and_place.gif)
-->

## Tabla de contenido
- [Descripción general](#descripción-general)
- [Arquitectura del sistema](#arquitectura-del-sistema)
- [Hardware](#hardware)
- [Software](#software)
- [Instalación y puesta en marcha](#instalación-y-puesta-en-marcha)
- [Uso](#uso)
- [Aplicación: pick and place](#aplicación-pick-and-place)
- [Limitaciones y trabajo futuro](#limitaciones-y-trabajo-futuro)
- [Autores](#autores)

## Descripción general
Los robots móviles manipuladores nacen de alguna forma por la necesidad de que un robot pueda aumentar su espacio de trabajo, pues el manipulador al estar fijo en su pedestal, su espacio de trabajo está delimitado por las longitudes de los eslabones del robot. Por otro lado visto desde la plataforma móvil, esta puede cargar y mover cosas por toda la planta, pero no puede manipular, descargar o interactuar con las estanterías o maquinaria. Por eso los robots móviles manipuladores nacen para mitigar esta problemática. Dada esta necesidad se hizo un prototipo de tal forma que se pueda empezar a aprender e investigar acerca de estos robots que son usados en distintos campos como manufactura e industria automotriz, logística (almacenes y comercio electrónico), entre otros campos.

## Arquitectura del sistema

```mermaid
flowchart LR
    IMU["IMU BNO085"] -->|I2C| RPI["Raspberry Pi 5<br/>Cinemática inversa"]
    CAM["Intel RealSense D435"] -->|USB| RPI
    LIDAR["RPLidar"] -->|USB| RPI
    RPI <-->|Serial| C1["Controlador iCreate 2"] --> BASE["Base móvil iCreate 2"]
    RPI <-->|Serial| C2["Controlador PincherX100"] --> ARM["Brazo PincherX100"]
    BAT1["Batería LiPo 4S"] --> SD["Step-down 5 V / 3 A"] --> RPI
    BAT2["Batería 14.4 V Ni-MH"] --> C1
    BAT3["Batería LiPo 3S"] --> C2
```

## Hardware

### Componentes (BOM)

| Componente | Referencia | Cantidad | Función |
|---|---|---|---|
| Plataforma móvil | iRobot Create 2 | 1 | Base móvil |
| Brazo robótico | Interbotix PincherX100 | 1 | Manipulador |
| Computador embebido | Raspberry Pi 5 | 1 | Procesamiento y cinemática inversa |
| Cámara | Intel RealSense D435 | 1 | Imagen RGB y profundidad |
| LiDAR | RPLidar | 1 | Escaneo 2D |
| IMU | BNO085 | 1 | Orientación del robot |
| Convertidor | Step-down 5 V / 3 A | 1 | Alimentación de la Raspberry Pi 5 |
| Batería | LiPo 4S | 1 | Alimentación del cómputo |
| Batería | Ni-MH 14.4 V | 1 | Alimentación de la base móvil |
| Batería | LiPo 3S | 1 | Alimentación del brazo |

> TODO: completar el modelo exacto del RPLidar, la capacidad de las baterías y los elementos de fijación.

### Montaje mecánico
- Modelos 3D / carcasa (STL, STEP): `cad`

Para el montaje mecánico de toda la estructura, hay que recalcar que se hicieron muchas modificaciones a la base móvil, puesto que la base móvil estaba en muy mal estado, pero cabe resaltar que el que estuviera así, dio la facilidad de poder agregar nuevas funcionalidades y aprovechar mucho del espacio. También vale la pena aclarar que respecto a los cálculos de elementos finitos, se hicieron para verificar algunos cálculos como los de pandeo, este archivo se encuentra también dentro de la carpeta de cad. Para el procedimiento del diseño mecánico he preparado una página en la que se muestra un poco más a detalle: [Proceso de diseño mecánico](https://jeisond0819.github.io/EnglishPBlog/)

## Software

### Stack

| Capa | Tecnología | Uso en el proyecto |
|---|---|---|
| Sistema operativo | Ubuntu 24.04 (Raspberry Pi 5) | Base del sistema |
| Middleware | ROS 2 Jazzy | Comunicación entre nodos |
| Lenguaje | C++ | Nodos de control y procesamiento |
| Cinemática inversa | TODO: modern_robotics o implementación propia | Cálculo de ángulos del PincherX100 |
| Control del brazo | ros2_control (forward_command_controller) | Envío de comandos a las articulaciones |
| Brazo | Interbotix ROS packages + DYNAMIXEL SDK | Control del PincherX100 por serial |
| Base móvil | create_robot (libcreate) | Control del iCreate 2 por Open Interface |
| Cámara | librealsense2 + realsense-ros | Imagen RGB y profundidad de la D435 |
| LiDAR | rplidar_ros | Escaneo 2D |
| IMU | BNO08x (I2C) — TODO: librería o driver usado | Orientación del robot |
| Visualización | RViz2 | Depuración y monitoreo |

> TODO: verificar que el controlador del brazo sea `forward_command_controller` y agregar las versiones de las librerías principales.

### Comunicación entre componentes

| Componente | Interfaz | Puerto / bus | Velocidad |
|---|---|---|---|
| iCreate 2 | Serial (USB) | /dev/ttyUSB0 | 115200 baud |
| PincherX100 | Serial (USB, U2D2) | /dev/ttyUSB1 | 1 Mbps |
| BNO085 | I2C | Bus 1, dir. 0x4A | 400 kHz |
| Intel D435 | USB 3.0 | — | — |
| RPLidar | USB-serial | /dev/ttyUSB2 | 115200 baud |

> TODO: confirmar que puertos, dirección I2C y velocidades coincidan con la configuración real.

### Nodos y tópicos

| Tópico | Tipo de mensaje | Descripción |
|---|---|---|
| /cmd_vel | geometry_msgs/msg/Twist | Comandos de velocidad para la base móvil |
| /arm/forward/commands | std_msgs/msg/Float64MultiArray | Comandos de posición para las articulaciones del brazo |

> TODO: agregar los tópicos de la cámara, el LiDAR y la IMU.

## Instalación y puesta en marcha

### Requisitos previos
- Ubuntu 24.04
- ROS 2 Jazzy
- colcon y rosdep
- librealsense2

> TODO: agregar cualquier otra dependencia instalada manualmente.

### Compilación del workspace
```bash
git clone https://github.com/JeisonD0819/MMR-Unal.git
cd MMR-Unal
source /opt/ros/jazzy/setup.bash
cd ros2_mmr_ws
rosdep install --from-paths src --ignore-src -r -y
colcon build
source install/setup.bash
```

Antes de inicializar los nodos, es importante que revise que tanto el PincherX100 como el iCreate 2 estén conectados a las interfaces que son, es decir que el PincherX100 debe de estar en la USB1 (`/dev/ttyUSB1`). Si estos no están así, desconecte ambos dispositivos y conéctelos en el orden que es, de esta forma se logra que los archivos funcionen de la mejor forma.

## Uso
```bash
ros2 launch create_bringup create_2.launch
ros2 launch my_robot_bringup my_robot_bringup.launch.xml
```
Estos dos comandos son para iniciar la plataforma móvil y el brazo robótico. Después de esto se puede jugar para mover la plataforma móvil con el nodo de teleop key para mandar mensajes a /cmd_vel, y para mover el manipulador, se puede usar el tópico /arm/forward/commands

```bash
ros2 run teleop_twist_keyboard teleop_twist_keyboard
ros2 topic pub --once /arm/forward/commands std_msgs/msg/Float64MultiArray "{data: [0.0, 0.0, 0.0, 0.0, 0.0, 0.0]}"
```

> TODO: indicar a qué articulación corresponde cada uno de los 6 valores y en qué unidades están (por ejemplo `[waist, shoulder, elbow, wrist_angle, gripper, ...]` en radianes).

## Aplicación: pick and place

Después de armado el robot, y teniendo en cuenta que ya todas las funcionalidades del robot funcionaban, era momento de darle una aplicación al robot en algunas de las aplicaciones que hemos revisado, en este caso la aplicación que se realizó fue la de un pick and place, esta aplicación se hizo para simular una aplicación de logística, es decir que llevamos un paquete de una estación a otra de tal forma de que este paquete pueda ser llevado de una estación a otra para poder ser llevado a donde se necesite.

> TODO: describir los pasos de la aplicación (por ejemplo: ir a la estación A, tomar el paquete, ir a la estación B, dejarlo), el comando o launch para ejecutarla y los resultados obtenidos (tasa de éxito, tiempo por ciclo).

**Video:** TODO: una línea que diga qué se ve en el video.

https://github.com/user-attachments/assets/17473b80-76be-4ecd-9504-a801818de3cb

## Limitaciones y trabajo futuro
- La Raspberry Pi 5 se alimenta con un step-down de 5 V / 3 A, por debajo de los 5 A recomendados; esto limita la corriente disponible en los puertos USB para la cámara y el LiDAR.
- El orden de conexión de los dispositivos USB debe respetarse manualmente. Como mejora, se pueden fijar los nombres de los puertos con reglas udev (por ejemplo `/dev/icreate` y `/dev/pincher`).

> TODO: agregar otras limitaciones encontradas y trabajo futuro.

## Autores
> TODO: integrantes, curso, universidad y semestre.

## Licencia
> TODO: definir la licencia del proyecto (por ejemplo MIT).