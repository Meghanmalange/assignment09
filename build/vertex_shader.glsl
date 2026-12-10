
#version 330 core

in vec4 b_position;
in vec4 b_color;
in vec2 b_tex_coord;
in vec3 b_normal;

uniform mat4 u_transform;
uniform mat4 u_model;

out vec4 s_color;
out vec2 s_tex_coord;
out vec3 s_world_position;
out vec3 s_world_normal;
out vec3 s_cube_direction;

void
main()
{
    s_color = b_color;
    s_tex_coord = b_tex_coord;
    s_world_position = (u_model * b_position).xyz;
    // The objects use uniform scaling.
    s_world_normal = mat3(u_model) * b_normal;
    s_cube_direction = b_position.xyz;
    gl_Position = u_transform * b_position;
}
