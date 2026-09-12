#pragma once
struct PhoneTorchComponent
{
    bool  isOn = false;
    float range = 10.f;   // portée du rayon
    float cooldown = 0.f;    // temps avant prochain flash
    float cooldownMax = 1.5f;
};