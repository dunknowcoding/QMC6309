# Simple QMC6309 Library for Arduino

This repo is forked from https://github.com/DanaClarkeIII/QMC6310. Huge THANKS to this author!

>QMC6310 3-Axis Hall Sensor Arduino Library
>
>Please read the libraries' documentation PDF: QMC6310 Arduino Library Documentation.pdf
## Usage
1. Download this repo as *.ZIP* file.
2. In Arduino IDE, add this *.ZIP* library.
3. #include "QMC6309.h"
4. Follow the example shown in **QMC6310 Arduino Library Documentation.pdf**, replace all **QMC6310** by **QMC6309**
## YouTube Channel
This repo is specially made for @NiusRobotLab

For QMC6309, prefer `examples/ReadAxes` over the older QMC6310 PDF.
Check for a 7-bit address of 0x7C and ID 0x90 at register 0x00. See the
[QST data sheet](https://www.qstcorp.com/upload/pdf/202512/7A7DE8DCC625401FBB333322DD87E567.pdf).
The output is raw signed counts. Use the default SDA and SCL pins of the board.
If NiusIMU is installed alongside this library, confirm which QMC6309.h
Arduino selected in the verbose build log.
