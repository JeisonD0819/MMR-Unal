# MMR-Unal
Implementation of Robot Movil Manipulator


![Foto o render del prototipo](fotos/MMR.jpeg)


# Descripción general
Los robos moviles manipuladores nacen de alguna forma por la necesidad de que un robot pueda aumentar su espacio de trabajo, pues el manipulador al estar fijo en su pedestal, su espacio de trabajo esta delimitado por las longitudes de los eslabones del robot. Por otro lado visto desde la plataforma movil, esta puede cargar y mover cosas por toda la planta, pero no puede manipular, descargar o interactuar con las estanterias o maquinaria. Por eso los robots moviles manipuladores nacen para mitigar esta problematica. Dada esta necesidad se hizo un prototipo de tal forma que se pueda empezar a aprender e investigar acerca de estos robots que son usados en distintos campos como Manufactura e industria automotriz, Logistica (Almacenes y comercio electronico), entre otros campos.

# Arquitectura del sistema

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

### Montaje mecánico
- Modelos 3D / carcasa (STL, STEP): `cad`

Para el montaje mecanico de toda la estructura, hay que recalcar que se hicieron muchas modificaciones a la base movil, puesto que la base movil estaba en muy mal estado, pero cabe resaltar que el que estuviera asi, dio la facilidad de poder agregar nuevas funcionalidades y aprovechar mucho del espacio.Tambien vale la pena aclarar que respecto a los calculos de elementos finitos, se hicieron para verificar algunos calculos como los de pandeo, este archivo se encuentra tambien dentro de la carpeta de cad. Para el procedimiento del diseño mecanico he preparado una pagina en la que se muestra un poco mas a detalle [Link Diseño](https://jeisond0819.github.io/EnglishPBlog/)


### Stack

| Capa | Tecnología | Uso en el proyecto |
|---|---|---|
| Sistema operativo | Ubuntu 24.04 (Raspberry Pi 5) | Base del sistema |
| Middleware | ROS 2 Jazzy | Comunicación entre nodos |
| Lenguaje | C++ | Nodos de control y procesamiento |
| Cinemática inversa | modern_robotics / ROS2 Controller | Cálculo de ángulos del PincherX100 |
| Brazo | Interbotix ROS packages + DYNAMIXEL SDK | Control del PincherX100 por serial |
| Base móvil | create_robot (libcreate) | Control del iCreate 2 por Open Interface |
| Cámara | librealsense2 + realsense-ros | Imagen RGB y profundidad de la D435 |
| LiDAR | rplidar_ros | Escaneo 2D |
| IMU |  BNO08x (I2C) | Orientación del robot |
| Visualización | RViz2 | Depuración y monitoreo |

### Comunicación entre componentes

| Componente | Interfaz | Puerto / bus | Velocidad |
|---|---|---|---|
| iCreate 2 | Serial (USB) | /dev/ttyUSB0 | 115200 baud |
| PincherX100 | Serial (USB, U2D2) | /dev/ttyUSB1 | 1 Mbps |
| BNO085 | I2C | Bus 1, dir. 0x4A | 400 kHz |
| Intel D435 | USB 3.0 | — | — |
| RPLidar | USB-serial | /dev/ttyUSB2 | 115200 baud |

## Instalación y puesta en marcha

### Requisitos previos
- Herramientas (IDE, toolchain, drivers)
- Sistema operativo probado

### Firmware
```bash
git clone https://github.com/JeisonD0819/MMR-Unal/tree/main
rm -rf CAD fotos
cd ros2_mmr_ws
colcon build
```

Cabe aclarar que se borran las carpetas de CAD, fotos. Porque estas no van a ser usadas. Por otro lado antes de inicializar los nodos, es importante que revise que tanto el pincherX100 como el icreate2 esten conectadas a las interfaz que son, es decir que el pincherx100 debe de estar en la USB1. Si estas no estan asi, desconecte ambos dispositivos y conectelos en el orden que es, de esta forma se logra que los archivos funciones de la mejor forma.

### Software de aplicación
```bash
ros2 launch create_bringup create_2.launch 
ros2 launch my_robot_bringup my_robot_bringup.launch.xml 
```
Estos dos comandos son para iniciar la plataforma movil y el brazo robotico. Despues de esto se puede jugar para mover la plataforma movil con el nodo de teleop key para mandar mensajes a /cmd_vel, y para mover el manipulador, se puede usar el topico /arm/forward/commands

```bash
ros2 run teleop_twist_keyboard teleop_twist_keyboard 
ros2 topic pub --once /arm/forward/commands std_msgs/msg/Float64MultiArray "{data: [0.0, 0.0, 0.0, 0.0, 0.0, 0.0]}"
```

### Aplicacion

Despues de armado el robot, y teniendo en cuenta que ya todas las funcionalidades del robot funcionaban, era momento de darle una aplicacion al robot en algunas de las aplicaciones que hemos revisado, en este caso la aplicacion que se realizo fue la de un pick and place, esta aplicacion se hizo para simular una aplicacion de logistica, es decir que llevamos un paquete de una estacion a otra de tal forma de que este paquete pueda ser llevado de una estacion a otra para poder ser llevado a donde se necesite.



https://github.com/user-attachments/assets/17473b80-76be-4ecd-9504-a801818de3cb




