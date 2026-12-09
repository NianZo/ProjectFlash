//
// Created by nic on 6/28/26.
//

#ifndef GODOT_CPP_TEMPLATE_BASEENEMY_H
#define GODOT_CPP_TEMPLATE_BASEENEMY_H

#include "godot_cpp/classes/control.hpp"
#include "godot_cpp/classes/sprite2d.hpp"
#include "godot_cpp/classes/timer.hpp"
#include "godot_cpp/classes/input_event.hpp"

namespace godot {

    class BaseEnemy : public Control {
        GDCLASS(BaseEnemy, Control)

    private:
        int counter = 0;
        const int MAX_HEALTH = 100;
        int health = MAX_HEALTH;
        Timer* respawnTimer;
        Sprite2D* sprite;
    public:
        bool alive = true;

    protected:
        static void _bind_methods();

    public:
        BaseEnemy();
        ~BaseEnemy();

        void _process(double delta) override;

        void _gui_input(const Ref<InputEvent>& event) override;
        void hit(int damage);
        void respawn();

        void setSprite(Sprite2D* sprite);
        Sprite2D* getSprite();

        void setHealth(int health);
        int getHealth();

        void setAlive(bool alive);
        bool getAlive();
    };
}

#endif // GODOT_CPP_TEMPLATE_BASEENEMY_H
