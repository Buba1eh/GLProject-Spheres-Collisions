#version 330 core
out vec4 FragColor;

uniform vec3 ourColor;

void main(){
	FragColor = vec4(ourColor, 1.0f);
	//FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);
}