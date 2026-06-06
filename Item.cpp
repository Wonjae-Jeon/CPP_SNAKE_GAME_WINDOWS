#include "Item.h"
#include "GameEngine.h"

// 일반 과일: 점수 증가 및 몸통 추가
void FruitItem::onEaten(GameEngine& engine) {
    engine.increaseScore(1);
    engine.setShouldAddBody(true); // 다음 update에서 몸통이 늘어나도록 설정
}

// 감점 아이템: 점수 감소 (0점 미만 하락 방지)
void PoisonItem::onEaten(GameEngine& engine) {
    // 감점 아이템 획득 시 점수 감소
    engine.decreaseScore(1);
    // 몸통의 길이가 3 이하로 줄어들 수 없도록 제한 조건 설정
    if (engine.getSnakeLength() > 3) {
        engine.setShouldRemoveBody(true); // 꼬리를 한 칸 더 지우도록 플래그 설정
    }
}

// 가속 아이템: 일정 시간 동안 게임 진행 속도 상승
void BoosterItem::onEaten(GameEngine& engine) {
    // 속도를 3만큼 증가시키고, 5초 동안 지속되도록 설정
    engine.startBooster(3, 5);
}