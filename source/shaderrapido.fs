#version 330
precision mediump float;

varying vec2 fragTexCoord;
varying vec4 fragColor;

uniform sampler2D texture0;
uniform float time;

void main()
{
    vec2 uv = fragTexCoord;
    uv.x += sin(uv.y * 5.0 + time * 2.0) *0.05;
    gl_FragColor = texture2D(texture0, uv) * fragColor;
}