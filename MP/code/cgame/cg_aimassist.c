#include "cg_aimassist.h"
#include "cg_local.h"
#include <math.h>

static cgAimAssistConfig_t cg_aimAssistConfig;
static vec3_t aimAssistAngleCorrection = {0, 0, 0};

void CG_AimAssist_Init(void) {
    cg_aimAssistConfig.enabled = 1; // Default: enabled
    cg_aimAssistConfig.maxDistance = 3000.0f;
    cg_aimAssistConfig.selectionRadius = 128.0f;
    cg_aimAssistConfig.adhesionRadius = 96.0f;
    cg_aimAssistConfig.adhesionYawSpeedMax = 0.6f;
    cg_aimAssistConfig.adhesionPitchSpeedMax = 0.6f;
    cg_aimAssistConfig.adhesionContributionPctMax = 0.25f;
    cg_aimAssistConfig.adhesionPlayerSpeedThreshold = 10.0f;
    cg_aimAssistConfig.frictionMaxDistance = 1024.0f;
    cg_aimAssistConfig.frictionOptimalDistance = 768.0f;
    cg_aimAssistConfig.frictionRadius = 96.0f;
    cg_aimAssistConfig.frictionOptimalRadius = 192.0f;
    cg_aimAssistConfig.frictionMultiplierMin = 1.0f;
    cg_aimAssistConfig.frictionMultiplierMax = 0.4f;
}

// Dummy target selection: finds closest enemy within selection radius
static centity_t* CG_AimAssist_FindTarget(vec3_t cameraPos, vec3_t forward) {
    float bestScore = -1.0f;
    centity_t* bestTarget = NULL;
    for (int i = 0; i < cg_maxClients.integer; i++) {
        centity_t* cent = &cg_entities[i];
        if (!cent->currentValid || cent->currentState.eType != ET_PLAYER || cent->currentState.number == cg.snap->ps.clientNum)
            continue;
        vec3_t targetPos;
        VectorCopy(cent->lerpOrigin, targetPos);
        vec3_t dir;
        VectorSubtract(targetPos, cameraPos, dir);
        float dist = VectorLength(dir);
        if (dist > cg_aimAssistConfig.maxDistance)
            continue;
        VectorNormalize(dir);
        float dot = DotProduct(forward, dir);
        if (dot < 0.0f)
            continue;
        float score = dot * (1.0f - dist / cg_aimAssistConfig.maxDistance);
        if (score > bestScore) {
            bestScore = score;
            bestTarget = cent;
        }
    }
    return bestTarget;
}

void CG_AimAssist_Update(void) {
    VectorClear(aimAssistAngleCorrection);
    if (!cg_aimAssistConfig.enabled)
        return;
    // Only apply for controller users (stub: always true for now)
    vec3_t cameraPos;
    vec3_t forward;
    VectorCopy(cg.refdef.vieworg, cameraPos);
    AngleVectors(cg.refdefViewAngles, forward, NULL, NULL);
    centity_t* target = CG_AimAssist_FindTarget(cameraPos, forward);
    if (!target)
        return;
    vec3_t targetPos;
    VectorCopy(target->lerpOrigin, targetPos);
    vec3_t dirToTarget;
    VectorSubtract(targetPos, cameraPos, dirToTarget);
    float dist = VectorLength(dirToTarget);
    if (dist > cg_aimAssistConfig.adhesionRadius)
        return;
    VectorNormalize(dirToTarget);
    vec3_t viewAngles;
    VectorCopy(cg.refdefViewAngles, viewAngles);
    vec3_t aimAngles;
    vectoangles(dirToTarget, aimAngles);
    float yawDelta = AngleSubtract(aimAngles[YAW], viewAngles[YAW]);
    float pitchDelta = AngleSubtract(aimAngles[PITCH], viewAngles[PITCH]);
    yawDelta = Q_clamp(yawDelta, -cg_aimAssistConfig.adhesionYawSpeedMax, cg_aimAssistConfig.adhesionYawSpeedMax);
    pitchDelta = Q_clamp(pitchDelta, -cg_aimAssistConfig.adhesionPitchSpeedMax, cg_aimAssistConfig.adhesionPitchSpeedMax);
    float contribution = 1.0f - (dist / cg_aimAssistConfig.adhesionRadius);
    contribution = Q_clamp(contribution, 0.0f, cg_aimAssistConfig.adhesionContributionPctMax);
    aimAssistAngleCorrection[YAW] = yawDelta * contribution;
    aimAssistAngleCorrection[PITCH] = pitchDelta * contribution;
}

void CG_AimAssist_Apply(float *viewAngles) {
    if (!cg_aimAssistConfig.enabled)
        return;
    viewAngles[YAW] += aimAssistAngleCorrection[YAW];
    viewAngles[PITCH] += aimAssistAngleCorrection[PITCH];
}
