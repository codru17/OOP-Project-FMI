#pragma once

#include "engine/ResourceHolder.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

class ResourceManager {
public:
    const sf::Texture& getTexture(const std::string& path) {
        return m_textures.get(path);
    }
    const sf::Font& getFont(const std::string& path) {
        return m_fonts.get(path);
    }
    const sf::SoundBuffer& getSoundBuffer(const std::string& path) {
        return m_sounds.get(path);
    }

private:
    ResourceHolder<sf::Texture> m_textures;
    ResourceHolder<sf::Font> m_fonts;
    ResourceHolder<sf::SoundBuffer> m_sounds;
};