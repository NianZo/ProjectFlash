//
// Created by nic on 6/28/26.
//

#include "BaseEnemy.h"
#include "godot_cpp/classes/input_event.hpp"
#include "godot_cpp/classes/input_event_mouse_button.hpp"

using namespace godot;

void BaseEnemy::_bind_methods() {
    //ClassDB::bind_method(D_METHOD("get_amplitude"), &GDExample::get_amplitude);
    //ClassDB::bind_method(D_METHOD("set_amplitude", "p_amplitude"), &GDExample::set_amplitude);

    //ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "amplitude"), "set_amplitude", "get_amplitude");

    //ClassDB::bind_method(D_METHOD("get_speed"), &GDExample::get_speed);
    //ClassDB::bind_method(D_METHOD("set_speed", "p_speed"), &GDExample::set_speed);

    //ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed", PROPERTY_HINT_RANGE, "0,20,0.01"), "set_speed", "get_speed");

    //ADD_SIGNAL(MethodInfo("position_changed", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::FLOAT, "speed")));
}

BaseEnemy::BaseEnemy()
{
    respawnTimer = memnew(Timer);
    respawnTimer->set_wait_time(10.0);
    respawnTimer->set_one_shot(true);
    respawnTimer->connect("timeout", godot::Callable(this, "respawn"));

    sprite = memnew(Sprite2D);
    sprite->set_texture(Texture2D::create("icon.svg"));
}

BaseEnemy::~BaseEnemy()
{
    memdelete(respawnTimer);
    memdelete(sprite);
}

void BaseEnemy::_process(double delta) {
    sprite->set_visible(alive);
}

void BaseEnemy::_gui_input(godot::InputEvent event) {
    godot::InputEventMouseButton* mouseButtonEvent = dynamic_cast<godot::InputEventMouseButton*>(&event);
    if (mouseButtonEvent && mouseButtonEvent->get_button_index() == MOUSE_BUTTON_LEFT && mouseButtonEvent->is_pressed()) {
        emit_signal("clicked", this);
    }
}

void BaseEnemy::hit(int damage) {
    health -= damage;
    if (health <= 0) {
        health = 0;
        alive = false;
        this->set_mouse_filter(Control::MOUSE_FILTER_IGNORE);
        respawnTimer->start();
    }
}

void BaseEnemy::respawn() {
    alive = true;
    health = MAX_HEALTH;
    this->set_mouse_filter(Control::MOUSE_FILTER_STOP);
}