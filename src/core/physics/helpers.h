#pragma once
#include "HandmadeMath.h"

namespace physics {

HMM_Quat euler_to_quat(HMM_Vec3 euler_degrees);
HMM_Vec3 quat_to_euler(HMM_Quat quat);

}  // namespace physics
