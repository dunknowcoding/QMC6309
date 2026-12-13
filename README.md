# Simple QMC6309 Library for Arduino

This repo is forked from https://github.com/DanaClarkeIII/QMC6310. Huge THANKS to this author!

Install this directory as an Arduino library and open **File → Examples → QMC6309 → ReadAxes**.
Use the board's default Wire bus. The inherited QMC6310 PDF describes
a different part. Do not substitute its register map or configuration.

## YouTube Channel
This repo is specially made for @NiusRobotLab

For QMC6309, prefer `examples/ReadAxes` over the older QMC6310 PDF.
Check for a 7-bit address of 0x7C and ID 0x90 at register 0x00. See the
[QST 13-52-22 Rev C, sections 9.1 and 9.2](https://www.qstcorp.com/upload/pdf/202512/7A7DE8DCC625401FBB333322DD87E567.pdf).
The output is raw signed counts. Use the default SDA and SCL pins of the board.
If NiusIMU is installed alongside this library, confirm which QMC6309.h
Arduino selected in the verbose build log.
