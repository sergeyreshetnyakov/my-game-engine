#pragma once
#include <vmath.h>

#include "HandmadeMath.h"

namespace physics {
quat euler_to_quat(HMM_Vec3 euler_degrees);
HMM_Vec3 quat_to_euler(quat q);
HMM_Vec3 v3_to_hmm_vec3(v3 v);
v3 hmm_vec3_to_v3(HMM_Vec3 hmm_v3);
}  // namespace physics
