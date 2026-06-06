#include "GameEngine.h"

#include <iostream> // standard input and output
#include <conio.h> // kbhit(), getch()
#include <stdlib.h> // srand(), rand()
#include <windows.h> // Sleep()
using namespace std;

// 콘솔 커서의 위치를 (X, Y)로 이동시키는 함수, <windows.h> 라이브러리 사용
void setCursorPosition(int x, int y) {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE); // 콘솔 출력 핸들 가져오기
	COORD coord = { (SHORT)x, (SHORT)y };          // 이동할 좌표 설정
	SetConsoleCursorPosition(hOut, coord);         // 커서 이동 실행
}

// 게임 실행 시 초기화
void GameEngine::initialize() {

	// 변수 초기화
	score = 0;
	speed = 3.0;
	snake_length = 3;
	should_add_body = false;
	should_remove_body = false;
	start_time = time(NULL);
	booster_active = false;
	booster_end_time = 0;
	active_booster_bonus = 0.0;

	// snake queue 초기화
	while (!snake.isEmpty()) {
		int x, y;
		snake.dequeue(x, y);
	}

	// 기존에 메모리가 할당되어 있다면 해제 및 초기화
	if (fruit_item != nullptr) {
		delete fruit_item;
		fruit_item = nullptr;
	}
	if (poison_item != nullptr) {
		delete poison_item;
		poison_item = nullptr;
	}
	if (booster_item != nullptr) {
		delete booster_item;
		booster_item = nullptr;
	}

	// 게임 프레임 2차원 배열 전체를 먼저 공백(' ')으로 완전히 초기화
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			frame[i][j] = ' ';
		}
	}

	// 외벽(가장자리 'A') 설정
	for (int i = 0; i < width; i++) {
		frame[0][i] = 'A';             // 맨 위쪽 벽
		frame[height - 1][i] = 'A';     // 맨 아래쪽 벽
	}
	for (int i = 0; i < height; i++) {
		frame[i][0] = 'A';             // 맨 왼쪽 벽
		frame[i][width - 1] = 'A';     // 맨 오른쪽 벽
	}

	// 내벽(안쪽 'W') 설정
	for (int i = 1; i < width - 1; i++) {
		frame[1][i] = 'W';             // 위쪽 내벽
		frame[height - 2][i] = 'W';     // 아래쪽 내벽
	}
	for (int i = 1; i < height - 1; i++) {
		frame[i][1] = 'W';             // 왼쪽 내벽
		frame[i][width - 2] = 'W';     // 오른쪽 내벽
	}

	// Placing head at random position in start
	srand(time(NULL));
	headxpos = (rand() % (width - 6)) + 4;
	headypos = (rand() % (height - 5)) + 2;

	frame[headypos][headxpos] = head;

	snake.enqueue(headxpos - 2, headypos);
	frame[headypos][headxpos - 2] = body_part;
	snake.enqueue(headxpos - 1, headypos);
	frame[headypos][headxpos - 1] = body_part;

	// 초기화 된 맵 출력
	print_map();

	// initializing snake direction to right
	snake_direction = Direction::RIGHT;

	game_over = false;

	// 모든 초기화가 끝나고 게임 루프에 진입하기 직전에 게임 시작 시간 기록
	start_time = time(NULL);

	Sleep(1000 / speed);
}

// 게임 프레임 업데이트
void GameEngine::update() {

	// 매 프레임마다 뱀의 몸통 길이 관리 플래그 초기화
	should_add_body = false; 
	should_remove_body = false;

	// 실시간 부스터 시간 감시 및 만료 처리
	if (booster_active) {
		// 현재 시간이 설정된 종료 시간 이상의 시간이 되는 순간 조건을 충족
		if (std::time(NULL) >= booster_end_time) {
			speed -= active_booster_bonus;	// 가속되었던 보너스 수치만큼 정확히 차감
			if (speed < 3.0) speed = 3.0;	// 속도가 시스템 기본값 미만으로 떨어지는 현상 방지 예외 처리

			active_booster_bonus = 0.0;	// 보너스 기록 초기화
			booster_active = false;	// 부스터 플래그 해제
		}
	}

	move_head(); // 이동 및 아이템 충돌 처리 수행

	// 일반 과일을 먹어 증가 플래그가 참이 된 경우 꼬리를 지우지 않음
	if (should_add_body) {
		snake_length++;
	} else if (should_remove_body) {
		// 감점 아이템을 먹었고 길이가 3보다 큰 경우 꼬리를 총 2번 지워서 길이를 1 줄임
		// 첫 번째 꼬리 제거 시행
		snake.dequeue(bodyxpos, bodyypos);
		frame[bodyypos][bodyxpos] = ' ';

		// 두 번째 꼬리 제거 시행(길이가 감소하는 효과)
		if (!snake.isEmpty()) {
			snake.dequeue(bodyxpos, bodyypos);
			frame[bodyypos][bodyxpos] = ' ';
		}
		snake_length--;
	} else {
		// 아무것도 먹지 않은 경우 꼬리를 한번만 지워 크기 유지
		snake.dequeue(bodyxpos, bodyypos);
		frame[bodyypos][bodyxpos] = ' ';
	}

	print_map();
	Sleep(1000 / speed);
}

// 일반 과일('0') 전용 생성 로직
void GameEngine::generate_fruit() {
	while (true) {
		int itemX = (rand() % (width - 7)) + 3;
		int itemY = (rand() % (height - 6)) + 3;

		// 빈 공간을 찾으면 아이템을 생성하고 루프 탈출
		if (frame[itemY][itemX] == ' ') {
			fruit_item = new FruitItem(itemX, itemY);
			frame[itemY][itemX] = fruit_item->getRep();
			break;
		}
	}
}

// 가속 아이템 무작위 생성 로직
void GameEngine::generate_booster() {
	while (true) {
		int itemX = (rand() % (width - 7)) + 3;
		int itemY = (rand() % (height - 6)) + 3;

		// 벽이나 뱀의 몸통, 혹은 이미 존재하는 일반 과일의 자리가 아닐 때만 생성
		// 빈 공간을 찾으면 아이템을 생성하고 루프 탈출
		if (frame[itemY][itemX] == ' ') {
			booster_item = new BoosterItem(itemX, itemY);
			frame[itemY][itemX] = booster_item->getRep();
			break;
		}
	}
}

void GameEngine::generate_poison() {
	while (true) {
		int itemX = (rand() % (width - 7)) + 3;
		int itemY = (rand() % (height - 6)) + 3;

		// 벽이나 뱀의 몸통, 혹은 이미 존재하는 일반 과일의 자리가 아닐 때만 생성
		// 빈 공간을 찾으면 아이템을 생성하고 루프 탈출
		if (frame[itemY][itemX] == ' ') {
			poison_item = new PoisonItem(itemX, itemY);
			frame[itemY][itemX] = poison_item->getRep();
			break;
		}
	}
}

// 가속 아이템 획득 시 동작(일정 시간 동안 속도 증가)
void GameEngine::startBooster(double speed_bonus, int duration_seconds) {
	if (!booster_active) {
		speed += speed_bonus;
		active_booster_bonus = speed_bonus;
		booster_active = true;
	}
	else {
		// 이미 부스터가 활성화되어 있다면 속도를 중첩하지 않고 시간만 연장
		// 게임 진행을 고려해 무한 가속 방지
	}
	// 현재 시간으로부터 duration_seconds 초 이후를 종료 시간으로 설정
	booster_end_time = std::time(NULL) + duration_seconds;
}

// 방향 전환
void GameEngine::change_direction(char dir) {

	switch (dir) {

	case 'w': 
	case 'W':
		// 현재 아래로 이동 중이 아닐 때만 위로 전환 가능
		if (snake_direction != Direction::DOWN) 
			snake_direction = Direction::UP;
		break;

	case 's': 
	case 'S':
		// 현재 위로 이동 중이 아닐 때만 아래로 전환 가능
		if (snake_direction != Direction::UP) 
			snake_direction = Direction::DOWN;
		break;

	case 'a': 
	case 'A':
		// 현재 오른쪽으로 이동 중이 아닐 때만 왼쪽으로 전환 가능
		if (snake_direction != Direction::RIGHT) 
			snake_direction = Direction::LEFT;
		break;

	case 'd': 
	case 'D':
		// 현재 왼쪽으로 이동 중이 아닐 때만 오른쪽으로 전환 가능
		if (snake_direction != Direction::LEFT) 
			snake_direction = Direction::RIGHT;
		break;

	default:
		break;
	}
}

// Move head (according to its current direction) to its next node
// also add score if head reaches fruit or game over when it reaches wall
void GameEngine::move_head() {

	snake.enqueue(headxpos, headypos);
	frame[headypos][headxpos] = body_part;

	switch (snake_direction) {
	case Direction::UP:
		headypos--;
		break;
	case Direction::DOWN:
		headypos++;
		break;
	case Direction::LEFT:
		headxpos--;
		break;
	case Direction::RIGHT:
		headxpos++;
		break;
	}

	// 일반 과일 충돌 검사
	if (fruit_item != nullptr && fruit_item->getX() == headxpos && fruit_item->getY() == headypos) {
		fruit_item->onEaten(*this);
		delete fruit_item;
		fruit_item = nullptr;
		generate_fruit(); // 먹힌 즉시 새로운 일반 과일 생성
	}
	// 감점 아이템 충돌 검사
	else if (poison_item != nullptr && poison_item->getX() == headxpos && poison_item->getY() == headypos) {
		poison_item->onEaten(*this);
		delete poison_item;
		poison_item = nullptr;
		generate_poison(); // 먹힌 즉시 새로운 감점 아이템 생성
	}
	// 가속 아이템 충돌 검사
	else if (booster_item != nullptr && booster_item->getX() == headxpos && booster_item->getY() == headypos) {
		booster_item->onEaten(*this);
		delete booster_item;
		booster_item = nullptr;
		generate_booster(); // 먹힌 즉시 새로운 가속 아이템 생성
	}

	// 벽이나 몸통 충돌 검사
	if (frame[headypos][headxpos] == 'W' || frame[headypos][headxpos] == 'A' ||frame[headypos][headxpos] == body_part) {
		game_over = true;
	}

	frame[headypos][headxpos] = head;
}

// print the frame
void GameEngine::print_map() {

	// 콘솔의 커서를 (0, 0)으로 이동
	setCursorPosition(0, 0);

	// 현재 시간 구하기 및 경과 시간(초) 계산
	std::time_t current_time = std::time(NULL);
	int elapsed_time = static_cast<int>(current_time - start_time);

	int minutes = elapsed_time / 60;
	int seconds = elapsed_time % 60;

	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			cout << frame[i][j];
		}
		if (i == 3)  cout << "    Use WASD keys";
		if (i == 4)  cout << "         W";
		if (i == 5)  cout << "       A + D";
		if (i == 6)  cout << "         S";
		if (i == 10) cout << "    Score: " << score << "    "; // 뒤에 공백을 추가하여 잔상 제거
		if (i == 11) cout << "    Status: " << (booster_active ? "boosted!" : "normal") << "    ";
		if (i == 12) {
			if (booster_active) {
				// 종료 예정 시간에서 현재 시간을 차감
				int remaining_time = static_cast<int>(booster_end_time - current_time);

				// 음수 출력 방지
				if (remaining_time < 0) 
					remaining_time = 0;
				cout << "    Booster: " << remaining_time << "s    ";
			}
			else {
				cout << "    Booster: 0s    ";
			}
		}
		if (i == 13) {
			cout << "    Time: ";
			if (minutes < 10) cout << "0"; // 10분 미만일 때 자릿수 채우기
			cout << minutes << ":";
			if (seconds < 10) cout << "0"; // 10초 미만일 때 자릿수 채우기
			cout << seconds << "    ";
		}
		cout << endl;
	}
}

// 게임 실행
void GameEngine::run() {

	char replay;

	do {
		// 화면 초기화
		system("cls");
		initialize();

		// 아이템 생성
		generate_fruit();
		generate_poison();
		generate_booster();

		// 게임 메인 루프: 종료 조건 달성 전까지 반복
		do {
			update();
			if (_kbhit())
				change_direction(_getch());
		} while (!game_over);

		cout << "Game Over. retry? (y/n): ";
		cin >> replay;

	} while (replay == 'y' || replay == 'Y');
}