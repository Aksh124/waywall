precision mediump float;

varying vec2 f_src_pos;
varying vec4 f_src_rgba;
varying vec4 f_dst_rgba;

// Used for drawing the cursor trail. The trail is a ribbon of triangles where f_src_pos.y goes from
// -1 on one edge to 1 on the other, which is used to fade out the edges of the ribbon.
void main() {
    float edge = 1.0 - smoothstep(0.5, 1.0, abs(f_src_pos.y));
    gl_FragColor = vec4(f_dst_rgba.rgb, f_dst_rgba.a * edge);
}

// vim:ft=glsl
