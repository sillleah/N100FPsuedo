#ifndef ENT_PLAYER_H
#define ENT_PLAYER_H

void entPlayerUpdate(float a, int b, int c);
void entPlayerSnackDecrement(void);
void entPlayerGiveHealth(int health);
void entPlayerGiveScoobySnack(int num);
void entPlayerDamage(int source, int amount);

#endif