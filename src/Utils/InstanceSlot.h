#pragma once

#include <cstdint>
#include <memory>

class GameObject;

struct InstanceSlot{

    std::unique_ptr<GameObject> instance = nullptr;
    std::uint32_t generation = 0;
    std::uint32_t m_ownIdx = 0; // Not really private but marked as member just to warn.

};