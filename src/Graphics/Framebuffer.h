#pragma once

#include <vector>

#include <glad/glad.h>
#include <SFML/Window/Window.hpp>

#include "Texture.h"


class Framebuffer final {
  public:
    Framebuffer();

    void create(GLuint width, GLuint height);

    const Texture2D* addTexture();
    const Texture2D* addDepthTexture(const sf::Window& window);
    void addRenderBuffer();
    void finish();

    void bind() const;

    static void unbind(const sf::Window& window);

  private:
    std::vector<Texture2D> m_attachments;
    GLuint m_width = 0;
    GLuint m_height = 0;
    GLuint m_rbo = 0;
    GLuint m_fbo = 0;

  public:
    Framebuffer& operator=(Framebuffer&& other) noexcept;
    Framebuffer(Framebuffer&& other) noexcept;
    ~Framebuffer();

    Framebuffer& operator=(Framebuffer& other) = delete;
    Framebuffer(Framebuffer& other) = delete;
};