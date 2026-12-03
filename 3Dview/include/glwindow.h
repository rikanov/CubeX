#pragma once
struct GLFWwindow;
class GLWindow {
public:
    GLWindow(int width,int height,const char* title);
    ~GLWindow();
    GLWindow(const GLWindow&)=delete;
    GLWindow& operator=(const GLWindow&)=delete;
    GLFWwindow* handle() const noexcept;
    void makeCurrent() const noexcept;
    void swapBuffers() const noexcept;
    bool shouldClose() const noexcept;
private:
    GLFWwindow* m_window=nullptr;
};
