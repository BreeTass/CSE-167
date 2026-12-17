#version 330 core

// Inputs to the fragment shader are outputs
// of the same name of the vertex shader
in vec2 canvas_coord; // range [-1,1]x[-1,1]

uniform vec2 center;
uniform float zoom;
uniform int maxiter;

// Output the frag color
out vec4 fragColor;

// HW1: You can define customized functions here,
// e.g. complex multiplications, helper functions
// for colormap etc.


vec2 cprod(const vec2 z1, const vec2 z2){

    float real = z1[0] * z2[0] - (z1[1] * z2[1]);
    float im = z1[0] * z2[1] + z1[1] * z2[0];
    return vec2(real, im);

}

float cabsval(const vec2 c) {

    float a = c[0] * c[0] + c[1] * c[1];
    return sqrt(a);

}

void main (void){
    
    vec2 c = center + zoom * canvas_coord;
    // HW1: Your implementation goes here. Compute
    // the value of the Mandelbrot fractal at
    // complex number c.  Then map the value to
    // some color.

    vec2 z = vec2(0.0, 0.0);
    float color = 0.0;

    for (int k = 0; k < maxiter; k++) {
        z = cprod(z, z) + c;
        if (cabsval(z) > 2) {
            color = (k * 1.0) / maxiter;
        }
    }
    
    // HW1: Replace the following default color
    fragColor = vec4(0, color, color, 1.0f);
}
