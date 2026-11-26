#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <iostream>
#include <math.h>
using namespace std;

int RollForDamage(){
    int fire = (rand() % 8) + 1;
    int slash = (rand() % 6) + 1; 
    int dmg = fire + slash;

    printf("Fire Damage: %d\n", fire);
    printf("Slashing Damage: %d\n", slash);
    printf("Total Damage: %d\n", dmg);

    return dmg;
}

int main(){
    srand(time(NULL));
    int hp;
    printf("How many hit points does the Ogre Lord have?\n");
    cin >> hp;

    while (hp > 0)
    {
        int dmg = RollForDamage();
        hp -= dmg;
        printf("Ogre Lord has %d hit points remaining\n", hp);
    }
    printf("Ogre Lord has been slain! \n");
}