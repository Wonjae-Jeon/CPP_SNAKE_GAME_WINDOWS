#pragma once

class GameEngine;

// Item 종류 구분
enum class ItemType {
	FRUIT, POISON, BOOSTER
};

class Item {

	// Item 클래스 필드 선언
	int xpos;
	int ypos;
	char representation;
	ItemType type;

public:
	Item(int x, int y, char rep, ItemType t) {
		this->xpos = x;
		this->ypos = y;
		this->representation = rep;
		this->type = t;
	}
	virtual ~Item() = default;
	// 아이템이 먹혔을 때의 효과를 정의하는 가상 함수
	virtual void onEaten(GameEngine& engine) = 0;

	// Getter 함수들
	int getX() const { return xpos; }
	int getY() const { return ypos; }
	char getRep() const { return representation; }
	ItemType getType() const { return type; }
};

// 일반 과일 클래스
class FruitItem : public Item {
public:
	FruitItem(int x, int y) : Item(x, y, '0', ItemType::FRUIT) {}
	virtual void onEaten(GameEngine& engine) override;
};

// 감점 아이템 클래스
class PoisonItem : public Item {
public:
	PoisonItem(int x, int y) : Item(x, y, 'X', ItemType::POISON) {}
	virtual void onEaten(GameEngine& engine) override;
};

// 가속 아이템 클래스
class BoosterItem : public Item {
public:
	BoosterItem(int x, int y) : Item(x, y, 'B', ItemType::BOOSTER) {}
	virtual void onEaten(GameEngine& engine) override;
};