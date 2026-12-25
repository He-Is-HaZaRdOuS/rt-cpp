#include "Geometry/Plane.h"

bool Plane::intersect(Ray ray, Hit &hit, const f32 tmin, const f32 tmax) const {
    const f32 denominator = ray.m_direction.dot(m_normal);
    if(denominator == 0.0f) {
        return false;
    }
    const f32 t = (m_d - ray.m_origin.dot(m_normal)) / denominator;

    /* if t-distance inside hit is smaller than current hit distance, do nothing */
    /* also discard when hit is outside the frustum ( < near && > far ) */
    if(hit.get_t() < t || t < tmin || t > tmax){
        return false;
    }

    hit.set_t(t);
    // Calculate the point of intersection
    Vector4 intersection_point = ray.m_origin + ray.m_direction * t;
    hit.m_Point = intersection_point.getVec3();
    // set hit material index to sphere material index
    hit.m_MaterialIndex = m_MaterialIndex;
    hit.set_normal(m_normal);
    hit.didHit = true;
    hit.m_Id = m_Id;
    hit.m_OutwardNormal = ray.m_direction.dot(hit.m_Normal) < 0;
    return true;
}

void Plane::shift(const Vector4 &offset) {
    /*nothing*/
}
