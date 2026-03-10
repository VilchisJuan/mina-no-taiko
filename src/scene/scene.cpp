#include "scene/scene.h"
#include "rendering/renderer.h"
#include "rendering/text_renderer.h"
#include "input/input_manager.h"
#include <algorithm>

namespace mnt {

void Scene::add_element(const std::string& name, std::unique_ptr<SceneElement> element) {
    elements_.push_back({name, std::move(element)});
}

void Scene::remove_element(const std::string& name) {
    elements_.erase(
        std::remove_if(elements_.begin(), elements_.end(),
                       [&](const ElementEntry& e) { return e.name == name; }),
        elements_.end());
}

SceneElement* Scene::get_element(const std::string& name) {
    for (auto& entry : elements_) {
        if (entry.name == name) {
            return entry.element.get();
        }
    }
    return nullptr;
}

void Scene::clear_elements() {
    for (auto& entry : elements_) {
        entry.element->on_exit();
    }
    elements_.clear();
}

void Scene::on_enter() {
    for (auto& entry : elements_) {
        entry.element->on_enter();
    }
}

void Scene::on_exit() {
    for (auto& entry : elements_) {
        entry.element->on_exit();
    }
}

void Scene::handle_input(const InputManager& input) {
    for (auto& entry : elements_) {
        entry.element->handle_input(input);
    }
}

void Scene::update(int64_t dt_us) {
    for (auto& entry : elements_) {
        entry.element->update(dt_us);
    }
}

void Scene::render(Renderer& renderer, TextRenderer& text) {
    for (auto& entry : elements_) {
        if (entry.element->visible()) {
            entry.element->render(renderer, text);
        }
    }
}

} // namespace mnt
