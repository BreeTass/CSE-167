#include "Spline.h"
#include <iostream>

// Implementation of Spline::Bezier, Spline::BSpline, Spline::Subdiv.
// Each of these functions have input
//    ControlCurve* control,
//    Curve* curve,
//   and some int for resolution.
// Each function should take information from control (specifically, the
// list of point positions control->P ) and add points to the 2nd curve.
// When these functions are called, curve->P is an empty vector<vec2>.
// You may use Curve::addPoint( glm::vec2 position ) to append a new point
// position to curve.

typedef std::vector<glm::vec2> vec2s;

// Some possible helper functions

// Given a list of points and t in [0,1], output Bezier point at t
glm::vec2 deCasteljau(vec2s P_in, float t){
    vec2s curr = P_in;

    while (curr.size() > 1) {
        vec2s temp;

        for (int i = 0; i < curr.size() - 1; i++) {

            glm::vec2 pt1 = curr[i];
            glm::vec2 pt2 = curr[i + 1];
            glm::vec2 combined = glm::mix(pt1, pt2, t);
            temp.push_back(combined);
        }
        curr = temp;
    }

    return curr[0];
}


glm::vec2 mixab(float a, float b, glm::vec2 pt1, glm::vec2 pt2, float t) {
    float coeff1 = (b - t) / (b - a);
    glm::vec2 p = coeff1 * pt1;

    float coeff2 = (t - a) / (b - a);
    glm::vec2 q = coeff2 * pt2;

    return p + q;
}

float min(float a, float b, float c, float d) {
    float ab = std::min(a, b);
    float cd = std::min(c, d);
    return std::min(ab, cd);
}

float max(float a, float b, float c, float d) {
    float ab = std::max(a, b);
    float cd = std::max(c, d);
    return std::max(ab, cd);
}

// Given 4 points and some t in [2,3], output the BSpline point at t
glm::vec2 BSplineHelper(glm::vec2 P1,
                        glm::vec2 P2,
                        glm::vec2 P3,
                        glm::vec2 P4, float t){

    float u = t - 2.0f;

    glm::vec2 F12t = mixab(0, 3, P1, P2, t);
    glm::vec2 F23t = mixab(1, 4, P2, P3, t);
    glm::vec2 F34t = mixab(2, 5, P3, P4, t);

    glm::vec2 F2tt = mixab(1, 3, F12t, F23t, t);
    glm::vec2 F3tt = mixab(2, 4, F23t, F34t, t);

    return mixab(2, 3, F2tt, F3tt, t);

}

// Given n points, find 2*n points that are the result of subdivision.
// vec2s SubdivLeft(vec2s P_in){}  // first n points
// vec2s SubdivRight(vec2s P_in){} // The (n+1)th to 2n-th points.

void Spline::Bezier(ControlCurve *control, Curve *curve, int resolution)
{
    vec2s points = control->P;

    for (int i = 0; i < resolution + 1; i++)
    {
        // t continuously ranges from 0 to 1
        float t = float(i) / float(resolution);
        // HW4: Your code goes here.
        glm::vec2 result = deCasteljau(points, t);
        curve->addPoint(result);
    }
}
void Spline::BSpline(ControlCurve *control, Curve *curve, int resolution)
{
    int n = control->size();
    vec2s points = control->P;

    if (n >= 4)
    { // We only do BSpline when there are at least 4 control points
        for (int i = 0; i < resolution + 1; i++)
        {
            // t continuously ranges from 1 to n-2
            float t = 1.f + float(n - 3) * float(i) / float(resolution);

            int k = floor(t);
            if (k < 1) {
                k = 1;
            }
            if (k > n - 3) {
                k = n - 3;
            }

            // HW4: Your code goes here
            glm::vec2 result = BSplineHelper(points[k - 1], points[k], points[k + 1], points[k + 2], t - k + 2);
            curve->addPoint(result);
        }
    }
}
void Spline::Subdiv(ControlCurve *control, Curve *curve, int subdivLevel)
{
    // HW4: Your code goes here
    // HW4: The result of subdivision should converge to the BSpline curve.
    //      You can design a recursion.  Or you can write for loops that subdivide
    //      the correct set of curve segments at each level.

    vec2s points = control->P;
    vec2s curr = points;

    for (int i = 0; i < subdivLevel; i++) {
        vec2s temp(curr.size() - 2 + curr.size() - 1);

        for (int k = 0; k < curr.size() - 1; k++)
        {
            glm::vec2 temp2;
            temp2 = 0.5f * (curr[k] + curr[k + 1]);
            temp[k * 2] = temp2;

        }

        for (int k = 1; k < curr.size() - 1; k++) {
            glm::vec2 temp2;
            temp2 = 0.25f * temp[2 * k - 2] + 0.5f * curr[k] + 0.25f * temp[2 * k];
            temp[2 * k - 1] = temp2;

        }

        curr = temp;
    }

    for (int i = 0; i < curr.size(); i++) {
        curve->addPoint(curr[i]);
    }


}
