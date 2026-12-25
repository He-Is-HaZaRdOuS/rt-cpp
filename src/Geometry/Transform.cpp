#include "Geometry/Transform.h"

bool Transform::intersect(Ray ray, Hit &hit, const f32 tmin, const f32 tmax) const {
    const Ray worldRay = ray;
    ray.m_origin = m_transform.mult(ray.m_origin);
    ray.m_direction = m_transform.mult(ray.m_direction);
    if(!m_object->intersect(ray, hit, tmin, tmax)) {
        return false;
    }

    const Vector4 normal0 = m_transform_normal.mult({hit.m_Normal.get_x(), hit.m_Normal.get_y(), hit.m_Normal.get_z(), 0});
    hit.m_Normal = normal0.getVec3();
    // Calculate the point of intersection in world space
    hit.m_Point = (worldRay.m_origin + worldRay.m_direction * hit.get_t()).getVec3();
    hit.m_Id = m_Id;
    hit.m_OutwardNormal = worldRay.m_direction.dot(hit.m_Normal) < 0;
    return true;
}

void Transform::shift(const Vector4 &offset) {
    /*nothing*/
}
