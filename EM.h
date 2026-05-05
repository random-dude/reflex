#ifndef EM_H
#define EM_H
#define electroMagnetsCount 3

const uint8_t electroMagnetPins[electroMagnetsCount];
void activateAllElectroMagnets();
void setupEM();
#endif