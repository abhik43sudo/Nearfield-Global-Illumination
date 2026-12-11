#version 450 core

out float FragColor;

void main(void)
{
    FragColor = gl_FragCoord.z;
}
