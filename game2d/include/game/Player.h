#pragma once

#include "engine/Entity.h"
#include "engine/Input.h"

class Player : public Entity {
public:
    Player(sf::Vector2f position, const Input& input);

    void update(float dt) override;
    void draw(sf::RenderTarget& target) const override;
    bool isDynamic() const override {return true;}

private:
    static constexpr float MOVE_SPEED = 300;
    static constexpr float SIZE = 48;
    static constexpr float GRAVITY = 1800;
    static constexpr float JUMP_SPEED = 800;
    static constexpr float MAX_FALL_SPEED = 1000;

    const Input& m_input;
    sf::RectangleShape m_shape;
};
