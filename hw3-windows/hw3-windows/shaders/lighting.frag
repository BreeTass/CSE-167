#version 330 core

in vec4 position; // raw position in the model coord
in vec3 normal;   // raw normal in the model coord

uniform mat4 modelview; // from model coord to eye coord
uniform mat4 view;      // from world coord to eye coord

// Material parameters
uniform vec4 ambient;
uniform vec4 diffuse;
uniform vec4 specular;
uniform vec4 emission;
uniform float shininess;

// Light source parameters
const int maximal_allowed_lights = 10;
uniform bool enablelighting;
uniform int nlights;
uniform vec4 lightpositions[ maximal_allowed_lights ];
uniform vec4 lightcolors[ maximal_allowed_lights ];

// Output the frag color
out vec4 fragColor;


void main (void){
    if (!enablelighting){
        // Default normal coloring (you don't need to modify anything here)
        vec3 N = normalize(normal);
        fragColor = vec4(0.5f*N + 0.5f , 1.0f);
    } else {
        vec4 posEye = modelview * position; // now in eye coords
        vec3 n = normalize(transpose(inverse(mat3(modelview))) * normal);
        vec3 v = normalize(vec3(-posEye.xyz));

        vec4 summation = vec4(0.0);

        for (int i = 0; i < nlights; i++)
        {
            vec3 lj = normalize((view * lightpositions[i]).xyz);
            vec3 hj = normalize(v + lj);

            float diff = max(dot(n, lj), 0.0);
            float spec = pow(max(dot(n, hj), 0.0), shininess);

            vec4 term1 = ambient;
            vec4 term2 = diffuse * diff;
            vec4 term3 = specular * spec;

            summation += (term1 + term2 + term3) * lightcolors[i];
        }

        fragColor = emission + summation;
        
    }
}