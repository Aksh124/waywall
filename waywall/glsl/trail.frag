precision mediump float;

varying vec2 f_src_pos;
varying vec4 f_src_rgba;
varying vec4 f_dst_rgba;

// f_src_pos.y goes from -1 to 1 across the width of the trail.
void main() {
    float edge = 1.0 - smoothstep(0.5, 1.0, abs(f_src_pos.y));
    gl_FragColor = vec4(f_dst_rgba.rgb, f_dst_rgba.a * edge);
}

// vim:ft=glsl
