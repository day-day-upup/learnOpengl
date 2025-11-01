#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

void framebuffer_size_callback(GLFWwindow* w, int width, int height);
void processInput(GLFWwindow* window);
int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);// 使用的是核心模式
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Learn opengl", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "window not created" << std::endl;
        glfwTerminate();
        return -1;

    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))//里面的传递的是一个函数指针
    {

        std::cout << "failed to load glad" << std::endl;
        return -1;
    }

    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);//视口  渲染窗口的大小
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
 
    const char* vShderSource =
        "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "void main() \n"
        "{\n"
        "gl_Position = vec4(aPos, 1.0);\n"
        "}\n";
    unsigned int vShder;
    vShder = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vShder, 1, &vShderSource, NULL);
    glCompileShader(vShder);
    int success;
    char infoLog[512];
    glGetShaderiv(vShder, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vShder, 1, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    
    }

    const char* fShaderSource =
        "out vec4 FragColor;\n"
        "void main()\n"
        "{\n"
        "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
        "}\n\0";
        /*"#version 330 core\n"
        "out vec4 fColor;\n"
        "void main()\n"
        "{\n"
        "fColor = vec4(1.0f, 0.5f, 0.2f,1.0f);\n"
        "}\n";*/

    unsigned int fShader;
    fShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fShader, 1, &fShaderSource, NULL);
    glCompileShader(fShader);

    glGetShaderiv(fShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fShader, 512, NULL, infoLog);
        std::cout << "fragement shader compoile failed" << infoLog << std::endl;
    }
    unsigned int shaderProgram;

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vShder);
    glAttachShader(shaderProgram, fShader);
    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "shader program linked failed" << infoLog << std::endl;
    }
    glUseProgram(shaderProgram);
    glDeleteShader(vShder);
    glDeleteShader(fShader);
    float vertexs[] = {
     -0.5f, -0.5f, 0.0f,
      0.5f, -0.5f, 0.0f,
      0.0f,  0.5f, 0.0f
    };
    unsigned int VAO;
    unsigned int vbo;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &vbo);
    glBindVertexArray(VAO);


    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexs), vertexs, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*) 0);
    glEnableVertexAttribArray(0);
    //glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
    // VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    glBindVertexArray(0);
    while (!glfwWindowShouldClose(window))//glfwWindowShouldClose 读取关闭标志 glfwSetWindowShouldClose(window, true); 这是状态设置
    {
        //glClearColor(0.2f, 0.3f, 0.3f, 1.0f);// 状态设置
        //glClear(GL_COLOR_BUFFER_BIT);// 状态使用
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glfwSwapBuffers(window);// 采用双缓冲的机制， 用这个用于交换颜色缓冲
        glfwPollEvents();//检查事件， 如键盘， 鼠标
        //
    }
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(shaderProgram);
    glfwTerminate();


    return 0;
}


void framebuffer_size_callback(GLFWwindow* w, int width, int height)
{
    glViewport(0, 0, width,  height);
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);// 设置关闭标志
    }
}