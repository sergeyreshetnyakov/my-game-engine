#include "helpers.h"

quat physics::euler_to_quat(HMM_Vec3 euler_degrees) {
    float half_x = HMM_ToRad(euler_degrees.X) * 0.5f;
    float half_y = HMM_ToRad(euler_degrees.Y) * 0.5f;
    float half_z = HMM_ToRad(euler_degrees.Z) * 0.5f;

    float cx = HMM_CosF(half_x), sx = HMM_SinF(half_x);
    float cy = HMM_CosF(half_y), sy = HMM_SinF(half_y);
    float cz = HMM_CosF(half_z), sz = HMM_SinF(half_z);

    quat q;
    // Y * X * Z order
    q.w = cy * cx * cz + sy * sx * sz;
    q.x = cy * sx * cz + sy * cx * sz;
    q.y = sy * cx * cz - cy * sx * sz;
    q.z = cy * cx * sz - sy * sx * cz;

    float len = sqrtf(q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
    if (len > 0.0f) {
        q.w /= len;
        q.x /= len;
        q.y /= len;
        q.z /= len;
    }
    return q;
}

HMM_Vec3 physics::quat_to_euler(quat q) {
    float len = sqrtf(q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
    if (len > 0.0f) {
        q.w /= len;
        q.x /= len;
        q.y /= len;
        q.z /= len;
    }

    HMM_Vec3 euler;

    float sin_x = 2.0f * (q.w * q.x - q.y * q.z);
    sin_x = HMM_Clamp(-1.0f, sin_x, 1.0f);
    euler.X = asinf(sin_x);

    float sin_y_cos_x = 2.0f * (q.w * q.y + q.x * q.z);
    float cos_y_cos_x = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
    euler.Y = atan2f(sin_y_cos_x, cos_y_cos_x);

    float sin_z_cos_x = 2.0f * (q.w * q.z + q.x * q.y);
    float cos_z_cos_x = 1.0f - 2.0f * (q.x * q.x + q.z * q.z);
    euler.Z = atan2f(sin_z_cos_x, cos_z_cos_x);

    euler.X *= HMM_RadToDeg;
    euler.Y *= HMM_RadToDeg;
    euler.Z *= HMM_RadToDeg;

    return euler;
}

HMM_Vec3 physics::v3_to_hmm_vec3(v3 v) {
    HMM_Vec3 hmm_vec3 = {.X = v.x, .Y = v.y, .Z = v.z};
    return hmm_vec3;
}

v3 physics::hmm_vec3_to_v3(HMM_Vec3 hmm_v3) {
    v3 vec3 = {.x = hmm_v3.X, .y = hmm_v3.Y, .z = hmm_v3.Z};
    return vec3;
}
