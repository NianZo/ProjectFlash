//
// Created by nic on 6/28/26.
//

#include "BaseEnemy.h"

#include "godot_cpp/classes/editor_interface.hpp"
#include "godot_cpp/classes/input_event.hpp"
#include "godot_cpp/classes/input_event_mouse_button.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/classes/scene_tree.hpp"

using namespace godot;

void BaseEnemy::_bind_methods() {
    //ClassDB::bind_method(D_METHOD("get_amplitude"), &GDExample::get_amplitude);
    //ClassDB::bind_method(D_METHOD("set_amplitude", "p_amplitude"), &GDExample::set_amplitude);
    ClassDB::bind_method(D_METHOD("hit"), &BaseEnemy::hit);
    ClassDB::bind_method(D_METHOD("respawn"), &BaseEnemy::respawn);

    ClassDB::bind_method(D_METHOD("setAlive", "alive"), &BaseEnemy::setAlive);
    ClassDB::bind_method(D_METHOD("getAlive"), &BaseEnemy::getAlive);
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "alive"), "setAlive", "getAlive");

    ClassDB::bind_method(D_METHOD("setHealth", "health"), &BaseEnemy::setHealth);
    ClassDB::bind_method(D_METHOD("getHealth"), &BaseEnemy::getHealth);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "health", PROPERTY_HINT_RANGE, "0,100,1"), "setHealth", "getHealth");

    //ClassDB::bind_method(D_METHOD("setSprite", "sprite"), &BaseEnemy::setSprite);
    //ClassDB::bind_method(D_METHOD("getSprite"), &BaseEnemy::getSprite);
    //ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "sprite", PROPERTY_HINT_RESOURCE_TYPE, "Sprite2D"), "setSprite", "getSprite");

    //ADD_SIGNAL(MethodInfo("position_changed", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::FLOAT, "speed")));
    ADD_SIGNAL(MethodInfo("clicked", PropertyInfo(Variant::OBJECT, "node")));
}

BaseEnemy::BaseEnemy()
{
    //this->set_owner(get_tree()->get_current_scene());
    //respawnTimer = memnew(Timer);
    //add_child(respawnTimer);
    respawnTimer = dynamic_cast<Timer*>(find_child("respawnTimer"));
    //respawnTimer->set_wait_time(10.0);
    //respawnTimer->set_one_shot(true);
    //respawnTimer->connect("timeout", godot::Callable(this, "respawn"));

    set_mouse_filter(Control::MOUSE_FILTER_STOP);

    //sprite = memnew(Sprite2D);
    sprite = dynamic_cast<Sprite2D*>(find_child("sprite"));

    //Ref<Texture2D> spriteResource = ResourceLoader::get_singleton()->load("icon.svg", "Texture2D");
    //sprite->set_texture(spriteResource);
    //add_child(sprite);
    //sprite->set_owner(get_tree()->get_edited_scene_root());
    //sprite->set_owner(EditorInterface::get_singleton()->get_edited_scene_root());
    //godot::MainLoop* main_loop = godot::Engine::get_singleton()->get_main_loop();
    //godot::SceneTree* tree = godot::Object::cast_to<godot::SceneTree>(main_loop);
}

BaseEnemy::~BaseEnemy()
{
    //memdelete(respawnTimer);
    //remove_child(sprite);
    //memdelete(sprite);
}

void BaseEnemy::_process(double delta) {
    //if (sprite) {
    //    sprite->set_visible(alive);
    //}
}

void BaseEnemy::_gui_input(const Ref<godot::InputEvent>& event) {
    Ref<godot::InputEventMouseButton> mouseButtonEvent = event;
    if (mouseButtonEvent.is_valid() && mouseButtonEvent->get_button_index() == MOUSE_BUTTON_LEFT && mouseButtonEvent->is_pressed()) {
        emit_signal("clicked", this);
        UtilityFunctions::print("BaseEnemy clicked");
        //sprite->set_visible(false);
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

void BaseEnemy::setSprite(Sprite2D* sprite) {
    //this->sprite = sprite;
    // Do nothing for now. I don't know how the lifetime of sprites from the editor are handled
}

Sprite2D* BaseEnemy::getSprite() {
    //return sprite;
}

void BaseEnemy::setHealth(int in_health) {
    this->health = in_health;
}

int BaseEnemy::getHealth() {
    return health;
}

void BaseEnemy::setAlive(bool alive) {
    this->alive = alive;
}

bool BaseEnemy::getAlive() {
    return alive;
}