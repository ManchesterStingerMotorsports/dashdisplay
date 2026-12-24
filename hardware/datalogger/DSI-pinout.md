# Datalogger J5 DSI connector

J5 was a 22-contact Hirose FH12-22S-0.5SH socket on F.Cu, at (169, 84.5) mm and 90° rotation. The original schematic used Connector:Conn_01x22_Socket. The two MP pads were mechanical anchors.

The table records the wiring before removal. Module1 is the CM5. The ten MIPI0 pins and the two I²C pins now have NC flags. Power and ground are shared rails.

| J5 contact | Former net | CM5 pin |
|---:|---|---:|
| 1 | GND | — |
| 2 | DPHY0_D0_N | 115 |
| 3 | DPHY0_D0_P | 117 |
| 4 | GND | — |
| 5 | DPHY0_D1_N | 121 |
| 6 | DPHY0_D1_P | 123 |
| 7 | GND | — |
| 8 | DPHY0_C_N | 127 |
| 9 | DPHY0_C_P | 129 |
| 10 | GND | — |
| 11 | DPHY0_D2_N | 133 |
| 12 | DPHY0_D2_P | 135 |
| 13 | GND | — |
| 14 | DPHY0_D3_N | 139 |
| 15 | DPHY0_D3_P | 141 |
| 16 | GND | — |
| 17 | NC | — |
| 18 | NC | — |
| 19 | GND | — |
| 20 | SCL0 | 80 |
| 21 | SDA0 | 82 |
| 22 | +3.3v | — |

The MIPI0 pairs were on CM5_HighSpeed. SCL0 and SDA0 came from CM5_GPIO through the top-level sheet. The 3.3 V supply was connected to J5.22.
