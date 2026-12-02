## Triangle deadzone

Features:  
• Corner triangles + side triangles + center deadzone  
• Paddle support for Heart Controller

Install: `./build.sh`  
Usage: `./enable.sh [corner size from 0-100 (default 35)]`

Also, in `/sys/module/xpad/parameters/` you can configure:
| Parameter    | Meaning                          |
| ------------ | -------------------------------- |
| g_deadzone   | Center deadzone percent          |
| g_corner     | Corner expansion percent         |
| g_side_outer | Outer edge triangle size percent |
| g_side_inner | Inner edge triangle size percent |
| g_side_depth | Edge triangle depth percent      |

Note - his is only tested with these controllers:  
• Thrustmaster Heart Controller  
• GameSir Pro G7 (Shadow Ember)  

The main deadzone shape stuff is in `xpad_corner_expand` inside `xpad.c`

Math is [here](https://www.desmos.com/calculator/ua0rrt9az8)  