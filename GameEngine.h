#pragma once

#include "Snake.h"
#include "Item.h"
#include <ctime>

enum class Direction {
	LEFT, RIGHT,
	UP,	DOWN
};

class GameEngine {

	// map dimensions
	const int width = 50, height = 20;

	// Game map frame
	char frame[20][50];

	// Speed of snake or Frames per second, recommended: 3
	double speed = 3.0;

	// Snake queue object
	Snake snake;

	// Snake head dimension
	int headxpos, headypos;

	// Snake body part dimension
	int bodyxpos, bodyypos;

	// Snake body and fruit
	char head = 'e'; // \351
	char body_part = 'o';

	// Score
	int score;

	// 플레이 시간 측정을 위한 변수
	std::time_t start_time;

	// boolian variable to tell if game is over or not
	bool game_over;

	// Directions
	Direction snake_direction;

	// Items
	Item* fruit_item = nullptr;	// 일반 과일 아이템
	Item* poison_item = nullptr; // 감점 아이템
	Item* booster_item = nullptr; // 가속 아이템

	// booster item 작동 관리를 위한 변수
	bool booster_active = false;	// 부스터 활성화 여부 플래그
	std::time_t booster_end_time = 0;	// 부스터가 종료될 예정 시간 (초 단위)
	double active_booster_bonus = 0.0;	// 현재 적용된 부스터 가속 수치 저장

	// 뱀의 길이를 실시간 관리하기 위한 변수
	int snake_length = 3;	// 뱀의 현재 길이를 저장 (초기값 3 = 머리 1 + 몸통 2)
	bool should_remove_body = false;  // 감점 아이템 획득 시 몸통을 줄이기 위한 플래그
	bool should_add_body = false;	// 과일 아이템 획득 시  몸통을 늘이기 위한 플래그

	//functions
public:
	// 소멸자: 프로그램 종료 혹은 재시작 시 메모리 누수 방지
	~GameEngine() {
		if (fruit_item != nullptr) delete fruit_item;
		if (booster_item != nullptr) delete booster_item;
		if (poison_item != nullptr) delete poison_item;
	}

	// 함수 선언
	void initialize(); // 초기화
	void update(); // 화면 업데이트
	void generate_fruit();   // 일반 과일 아이템 생성 함수
	void generate_booster(); // 가속 아이템 생성 함수
	void generate_poison();	// 감점 아이템 생성 함수
	void startBooster(double speed_bonus, int duration_seconds); // 가속 진행
	void change_direction(char dir); // 뱀의 진행 방향 관리
	void move_head(); // 방향의 따른 뱀의 이동 진행
	void print_map(); // 화면 출력
	void run(); // 메인 루프 실행
	

	// Item 클래스들과 상호작용하기 위한 인터페이스
	void increaseScore(int val) { score += val; }
	void decreaseScore(int val) { score = (score - val < 0) ? 0 : score - val; }
	int getSnakeLength() { return snake_length; }
	void setShouldAddBody(bool b) { should_add_body = b; }
	void setShouldRemoveBody(bool b) { should_remove_body = b; }
	bool isBoosterActive() { return booster_active; }
};