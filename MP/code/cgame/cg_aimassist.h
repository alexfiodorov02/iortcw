#ifndef CG_AIMASSIST_H
#define CG_AIMASSIST_H

#include "cg_local.h"

// Config variables for aim assist
typedef struct {
    int enabled;
    float maxDistance;
    float selectionRadius;
    float adhesionRadius;
    float adhesionYawSpeedMax;
    float adhesionPitchSpeedMax;
    float adhesionContributionPctMax;
    float adhesionPlayerSpeedThreshold;
    float frictionMaxDistance;
    float frictionOptimalDistance;
    float frictionRadius;
    float frictionOptimalRadius;
    float frictionMultiplierMin;
    float frictionMultiplierMax;
} cgAimAssistConfig_t;

void CG_AimAssist_Init(void);
void CG_AimAssist_Update(void);
void CG_AimAssist_Apply(float *viewAngles);

#endif // CG_AIMASSIST_H
