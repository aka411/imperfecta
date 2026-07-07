#include <collision-system/collision_detection_methods.h>
#include <iostream>


namespace imperfecta
{


    bool isColliding(const AABB2D& a, const AABB2D& b, ContactManifold& contactManifold)
    {



       
        const auto maxA = a.max;
        const auto minA = a.min;


        const auto maxB = b.max;
        const auto minB = b.min;



        if ((minA.x <= minB.x && minB.x <= maxA.x) || (minA.x <= maxB.x && maxB.x <= maxA.x))
        {
            if ((minA.y <= minB.y && minB.y <= maxA.y) || (minA.y <= maxB.y && maxB.y <= maxA.y))
            {

                const auto centreA = (a.min + a.max) / 2.0f;
                const auto centreB = (b.min + b.max) / 2.0f;

                //Collision has occured 
                const auto centreToCenter = centreB - centreA;

                const float widthA = maxA.x - minA.x;
                const float widthB = maxB.x - minB.x;

                const float heightA = maxA.y - minA.y;
                const float heightB = maxB.y - minB.y;

                const float totalHalfWidth = (widthA + widthB) * 0.5f;
                const float totalHalfHeight = (heightA + heightB) * 0.5f;


                const float diffX =  totalHalfWidth - std::abs(centreToCenter.x);
                const float diffY =  totalHalfHeight - std::abs(centreToCenter.y);
                
                contactManifold.countOfContactPoints = 1;


                if (std::abs(centreToCenter.x)/ totalHalfWidth > std::abs(centreToCenter.y)/ totalHalfHeight)
                {
                    //x overlapp more

                    const float sign = (centreToCenter.x >= 0) ? 1.f : -1.0f;// + means from right side relative to A

                    contactManifold.collisionNormal = { -sign * 1.0f,0.0f,0.0f};
                    contactManifold.penetrationDepth = diffX;
                    contactManifold.contactPoints[0].localPointA = -contactManifold.collisionNormal * widthA * 0.5f;
                    contactManifold.contactPoints[0].localPointB = contactManifold.collisionNormal * widthB * 0.5f;
               
                }
                else
                {
                    const float sign = (centreToCenter.y >= 0) ? 1.f : -1.0f;// + means from top side relative to A
                    contactManifold.collisionNormal = { 0.0f,-sign *1.0f,0.0f };
                    contactManifold.penetrationDepth = diffY;
                    contactManifold.contactPoints[0].localPointA = -contactManifold.collisionNormal * heightA * 0.5f;
                    contactManifold.contactPoints[0].localPointB = contactManifold.collisionNormal * heightB * 0.5f;
                  
                }






                return true;
            }

        }



        return false;


    }




    bool isColliding(const Circle& a, const Circle& b, ContactManifold& contactManifold)
    {

        const float RADIUS_SQUARED_SUM = a.radius * a.radius + b.radius * b.radius;
        const auto ba = a.center - b.center;
        const float CENTER_TO_CENTER_DISTANCE_SQUARED = glm::abs(glm::dot(ba, ba));


        if (CENTER_TO_CENTER_DISTANCE_SQUARED < RADIUS_SQUARED_SUM)
        {
            return false;
        }




        const float PENETRATION_DEPTH = glm::sqrt(RADIUS_SQUARED_SUM) - glm::sqrt(CENTER_TO_CENTER_DISTANCE_SQUARED);
        const auto normal = glm::normalize(ba);// b to a 

        contactManifold.collisionNormal = { normal,0.0f };
        contactManifold.penetrationDepth = PENETRATION_DEPTH;
        contactManifold.countOfContactPoints = 1;

        ContactPoint contactPoint;
        contactPoint.localPointA = -contactManifold.collisionNormal * a.radius;
        contactPoint.localPointB = contactManifold.collisionNormal * b.radius;


        contactManifold.contactPoints[0] = contactPoint;

        return true;
    }


}