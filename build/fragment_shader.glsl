#version 330 core

out vec4 fColor;

in vec4 s_color;
in vec2 s_tex_coord;
in vec3 s_world_position;
in vec3 s_world_normal;
in vec3 s_cube_direction;

uniform sampler2D u_texture;
uniform samplerCube u_cube_texture;
uniform vec3 u_camera_position;
uniform vec4 u_diffuse_color;
uniform int u_surface_effect;

void main()
{
    if (u_surface_effect == 1) {
        fColor = texture(u_texture, s_tex_coord);
    } else if (u_surface_effect == 2) {
        fColor = u_diffuse_color;
    } else if (u_surface_effect == 3) {
        vec3 incident = normalize(s_world_position - u_camera_position);
        vec3 direction = reflect(incident, normalize(s_world_normal));
        fColor = texture(u_cube_texture, direction);
    } else if (u_surface_effect == 4) {
        fColor = texture(u_cube_texture, s_cube_direction);
    } else {
        fColor = s_color;
    }
}
