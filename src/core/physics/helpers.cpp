#include "helpers.h"

#include "HandmadeMath.h"

HMM_Quat physics::euler_to_quat(HMM_Vec3 euler_degrees) {
    float rx = euler_degrees.X * HMM_DegToRad;
    float ry = euler_degrees.Y * HMM_DegToRad;
    float rz = euler_degrees.Z * HMM_DegToRad;

    HMM_Quat qx = HMM_QFromAxisAngle_RH(HMM_V3(1.0f, 0.0f, 0.0f), rx);
    HMM_Quat qy = HMM_QFromAxisAngle_RH(HMM_V3(0.0f, 1.0f, 0.0f), ry);
    HMM_Quat qz = HMM_QFromAxisAngle_RH(HMM_V3(0.0f, 0.0f, 1.0f), rz);

    return HMM_MulQ(qy, HMM_MulQ(qx, qz));
}

HMM_Vec3 physics::quat_to_euler(HMM_Quat quat) {
    HMM_Vec3 euler;

    float sinr_cosp = 2.0f * (quat.W * quat.X + quat.Y * quat.Z);
    float cosr_cosp = 1.0f - 2.0f * (quat.X * quat.X + quat.Y * quat.Y);
    euler.X = atan2f(sinr_cosp, cosr_cosp) * HMM_RadToDeg;

    float sinp = 2.0f * (quat.W * quat.Y - quat.Z * quat.X);
    if (fabsf(sinp) >= 1.0f)
        euler.Y = copysignf(HMM_PI / 2.0f, sinp) * HMM_RadToDeg;
    else
        euler.Y = asinf(sinp) * HMM_RadToDeg;

    float siny_cosp = 2.0f * (quat.W * quat.Z + quat.X * quat.Y);
    float cosy_cosp = 1.0f - 2.0f * (quat.Y * quat.Y + quat.Z * quat.Z);
    euler.Z = atan2f(siny_cosp, cosy_cosp) * HMM_RadToDeg;

    return euler;
}
