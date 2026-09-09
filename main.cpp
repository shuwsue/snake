#include <iostream>
#include <deque>
#include <windows.h>
#include <ctime>
#include <random>
#include <conio.h>

class Snake {
public:
	int HeadX;
	int HeadY;
	char direction = 'd'; // 默认向右移动
	std::deque<std::pair<int, int>> s;

	Snake(int hx, int hy) : HeadX(hx), HeadY(hy) {
		s.push_back({ HeadY, HeadX - 2 });
		s.push_back({ HeadY, HeadX - 1 });
		s.push_back({ HeadY, HeadX });
	}

	void move();
	void setDirection(char d);
};

void Snake::setDirection(char d) {
	// 防止180度掉头
	if ((direction == 'w' && d == 's') ||
		(direction == 's' && d == 'w') ||
		(direction == 'a' && d == 'd') ||
		(direction == 'd' && d == 'a')) {
		return;
	}
	direction = d;
}

void Snake::move() {
	// 非阻塞检测键盘输入
	if (_kbhit()) {
		setDirection(_getch());
	}

	switch (direction) {
	case 'd':
		HeadX += 1;
		break;
	case 'w':
		HeadY -= 1;
		break;
	case 's':
		HeadY += 1;
		break;
	case 'a':
		HeadX -= 1;
		break;
	}

	// 边界环绕
	if (HeadX > 20) HeadX = 0;
	if (HeadX < 0) HeadX = 20;
	if (HeadY > 20) HeadY = 0;
	if (HeadY < 0) HeadY = 20;

	s.push_back({ HeadY, HeadX });
}

class square {
public:
	char sq[21][21];
	Snake snake;
	std::pair<int, int> food;
	bool gameOver = false;

	square(Snake S) : snake(S) {
		clearBoard();
		spawnFood();
		drawSnake();
	}

	void clearBoard() {
		for (int i = 0; i < 21; i++) {
			for (int j = 0; j < 21; j++) {
				sq[i][j] = ' ';
			}
		}
	}

	void drawSnake() {
		for (const auto& elem : snake.s) {
			sq[elem.first][elem.second] = '*';
		}
		sq[snake.s.back().first][snake.s.back().second] = '@';
	}

	void spawnFood() {
		static std::mt19937 gen(static_cast<unsigned>(time(0)));
		std::uniform_int_distribution<int> dist(0, 20);

		int fx, fy;
		do {
			fx = dist(gen);
			fy = dist(gen);
		} while (sq[fy][fx] == '*' || sq[fy][fx] == '@');

		food = { fy, fx };
		sq[fy][fx] = 'O';
	}

	bool checkCollision() {
		// 检测头部是否与身体碰撞（跳过最后一个元素即头部本身）
		for (size_t i = 0; i < snake.s.size() - 1; i++) {
			if (snake.s[i].first == snake.HeadY &&
				snake.s[i].second == snake.HeadX) {
				return true;
			}
		}
		return false;
	}

	void update() {
		snake.move();

		// 检测是否吃到食物
		bool ateFood = (snake.HeadY == food.first && snake.HeadX == food.second);

		if (!ateFood) {
			snake.s.pop_front(); // 没吃到食物则移除尾部
		}
		else {
			spawnFood();
		}

		// 检测碰撞
		if (checkCollision()) {
			gameOver = true;
			return;
		}

		clearBoard();
		drawSnake();
		sq[food.first][food.second] = 'O';
	}

	void prt() {
		system("cls"); // 清屏
		for (int i = 0; i < 21; i++) {
			for (int j = 0; j < 21; j++) {
				std::cout << sq[i][j];
			}
			std::cout << "\n";
		}
		std::cout << "使用 WASD 控制方向，撞到自己游戏结束\n";
	}
};

int main() {
	Snake S(10, 10);
	square SQ(S);

	while (!SQ.gameOver) {
		SQ.update();
		SQ.prt();
		Sleep(200); // 控制游戏速度
	}

	std::cout << "游戏结束！\n";
	return 0;
}

