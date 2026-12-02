#ifndef EN_SCU_H
#define EN_SCU_H

#include "sh2_common.h"
#include "Enemy/en_common.h"

#define ENEMY_SCU_MODE_DUMMY                    0
#define ENEMY_SCU_MODE_AUTOMATIC                1
#define ENEMY_SCU_MODE_SLEEP                    2
#define ENEMY_SCU_MODE_GO_PLAYABLE              3
#define ENEMY_SCU_MODE_EVENT                    4
#define ENEMY_SCU_MODE_HAND                     5
#define ENEMY_SCU_MODE_WAIT_REGENERATE          6

#define ENEMY_SCU_STATE_WANDER                  0
#define ENEMY_SCU_STATE_PRECAUTION              1
#define ENEMY_SCU_STATE_CHASE                   2
#define ENEMY_SCU_STATE_BACKWARD                3
#define ENEMY_SCU_STATE_AMBUSH                  4
#define ENEMY_SCU_STATE_WAIT_CAR                5
#define ENEMY_SCU_STATE_CRAWL                   6
#define ENEMY_SCU_STATE_ATTACK                  7       
#define ENEMY_SCU_STATE_DAMAGE                  8      
#define ENEMY_SCU_STATE_CONFUSE                 9      
#define ENEMY_SCU_STATE_DOWN                    10
#define ENEMY_SCU_STATE_DYING                   11

void enSCUInitData(EnLOCAL_DATA* dp);
void enSCUCtrlMain(EnLOCAL_DATA* dp);

#endif // EN_SCU_H
