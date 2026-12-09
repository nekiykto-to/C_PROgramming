#pragma once

typedef Player {
    Point position;
    int hp;
    int real_hp;
    Inventory inventory;
    Weapon current_weapon;
    Armor current_armor;
} Player;
