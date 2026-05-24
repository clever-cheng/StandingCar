#ifndef __ALG_ANGLECAL_H
#define __ALG_ANGLECAL_H

// #include <stdint.h>

extern int16_t AX, AY, AZ, GX, GY, GZ;

void ACC_Ang_Caculate(void);
void Gyro_Ang_Caculate(void);
void ComplementaryFilter(int16_t anx, int16_t any, int16_t anz,
                         int16_t gyx, int16_t gyy, int16_t gyz,
                         float *pitch_out, float *roll_out);

#endif
