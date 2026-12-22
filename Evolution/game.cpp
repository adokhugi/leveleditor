#include "game.h"

bool Game::Initialize(GL_Window* window, Keys* keys, DWORD tickCount)
{
	int i;

	g_window = window;
	g_keys = keys;
	g_mouse = window->mouse;

	glEnable(GL_POINT_SMOOTH);
	glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
	glEnable(GL_LINE_SMOOTH);
	glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

	glClearColor(0, 0.0, 0.3f, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	GlobalStatics globalStatics;
	gluOrtho2D(0.0, globalStatics.worldX, 0.0, globalStatics.worldY);

	glAlphaFunc(GL_GREATER, 0.1f);
	glEnable(GL_ALPHA_TEST);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);

	GLuint color[3] = { 0, 0, 0 };

	srand(tickCount);
	spacePressed = false;
	keyPressed = new Keys();
	levelEditorDrawMode = Solid;
	mouse = new Mouse();
	newElementActive = false;
	levelSizeX = globalStatics.worldX;
	levelSizeY = globalStatics.worldY;
	currentPosX = 0;
	currentPosY = 0;
	gameState = LevelEditor;

	return true;
}

void Game::NewGame(DWORD tickCount)
{
}

void Game::EnterDinosaur(DWORD tickCount)
{
}

void Game::NewGame_Sub(DWORD tickCount)
{
}

void Game::Deinitialize()
{
}

void Game::Update_LevelEditor(DWORD tickCount, DWORD lastTickCount)
{
	GlobalStatics globalStatics;

	if (g_mouse->buttonPressed != mouse->buttonPressed)
	{
		if (g_mouse->buttonPressed)
		{
			if (!newElementActive)
			{
				newElement = new LevelDrawElement();
				newElement->type = levelEditorDrawMode;
				newElement->coordX0 = g_mouse->coordX;
				newElement->coordY0 = globalStatics.worldY - g_mouse->coordY;
				newElementActive = true;
			}
			else
			{
				unsigned int newElement_coordX0 = newElement->coordX0;
				unsigned int newElement_coordY0 = newElement->coordY0;
				unsigned int newElement_coordX1 = g_mouse->coordX;
				unsigned int newElement_coordY1 = globalStatics.worldY - g_mouse->coordY;
				newElement->coordX0 = min(newElement_coordX0, newElement_coordX1);
				newElement->coordX1 = max(newElement_coordX0, newElement_coordX1);
				newElement->coordY0 = min(newElement_coordY0, newElement_coordY1);
				newElement->coordY1 = max(newElement_coordY0, newElement_coordY1);

				switch (levelEditorDrawMode)
				{
				case Delete:
				{
					std::list<LevelDrawElement*>::iterator it;

					it = level.begin();
					while (it != level.end())
					{
						if (newElement->coordX0 <= (*it)->coordX0
							&& newElement->coordY0 <= (*it)->coordY0
							&& newElement->coordX1 >= (*it)->coordX1
							&& newElement->coordY1 >= (*it)->coordY1)
						{
							it = level.erase(it);
						}
						else
						{
							it++;
						}
					}
				}
				break;

				case Solid:
				case Player:
				case EnemyChar:
					newElement->coordX0 += currentPosX;
					newElement->coordX1 += currentPosX;
					newElement->coordY0 += currentPosY;
					newElement->coordY1 += currentPosY;
					level.push_back(newElement);
					break;
				}

				newElementActive = false;
			}
		}

		mouse->buttonPressed = g_mouse->buttonPressed;
	}

	if (g_keys->keyDown['0'])
	{
		keyPressed->keyDown['0'] = true;
	}
	else if (keyPressed->keyDown['0'] && !g_keys->keyDown['0'])
	{
		levelEditorDrawMode = Delete;
		keyPressed->keyDown['0'] = false;
	}

	if (g_keys->keyDown['1'])
	{
		keyPressed->keyDown['1'] = true;
	}
	else if (keyPressed->keyDown['1'] && !g_keys->keyDown['1'])
	{
		levelEditorDrawMode = Solid;
		keyPressed->keyDown['1'] = false;
	}

	if (g_keys->keyDown['2'])
	{
		keyPressed->keyDown['2'] = true;
	}
	else if (keyPressed->keyDown['2'] && !g_keys->keyDown['2'])
	{
		levelEditorDrawMode = Player;
		keyPressed->keyDown['2'] = false;
	}

	if (g_keys->keyDown['3'])
	{
		keyPressed->keyDown['3'] = true;
	}
	else if (keyPressed->keyDown['3'] && !g_keys->keyDown['3'])
	{
		levelEditorDrawMode = EnemyChar;
		keyPressed->keyDown['3'] = false;
	}

	if (g_keys->keyDown['L'])
	{
		keyPressed->keyDown['L'] = true;
	}
	else if (keyPressed->keyDown['L'] && !g_keys->keyDown['L'])
	{
		LoadLevel();
		keyPressed->keyDown['L'] = false;
	}

	if (g_keys->keyDown['S'])
	{
		keyPressed->keyDown['S'] = true;
	}
	else if (keyPressed->keyDown['S'] && !g_keys->keyDown['S'])
	{
		SaveLevel();
		keyPressed->keyDown['S'] = false;
	}

	if (g_keys->keyDown[VK_UP])
	{
		currentPosY++;
	}

	if (g_keys->keyDown[VK_DOWN])
	{
		if (currentPosY > 0) currentPosY--;
	}

	if (g_keys->keyDown[VK_LEFT])
	{
		if (currentPosX > 0) currentPosX--;
	}

	if (g_keys->keyDown[VK_RIGHT])
	{
		currentPosX++;
	}
}

void Game::LoadLevel()
{
	std::ifstream file;
	file.open("level0.sav");
	file.read((char *)&levelSizeX, sizeof(unsigned int));
	file.read((char *)&levelSizeY, sizeof(unsigned int));
	level.clear();
	while (file.peek() != EOF)
	{
		LevelDrawElement *i = new LevelDrawElement();
		file.read((char *)&i->type, sizeof(LevelEditorDrawModes));
		file.read((char *)&i->coordX0, sizeof(unsigned int));
		file.read((char *)&i->coordY0, sizeof(unsigned int));
		file.read((char *)&i->coordX1, sizeof(unsigned int));
		file.read((char *)&i->coordY1, sizeof(unsigned int));
		level.push_back(i);
	}
	file.close();
	currentPosX = 0;
	currentPosY = 0;
}

void Game::SaveLevel()
{
	for (auto const& i : level)
	{
		levelSizeX = max(levelSizeX, i->coordX1);
		levelSizeY = max(levelSizeY, i->coordY1);
	}
	std::ofstream file;
	file.open("level0.sav");
	file.write((const char *)&levelSizeX, sizeof(unsigned int));
	file.write((const char *)&levelSizeY, sizeof(unsigned int));
	for (auto const& i : level)
	{
		file.write((const char *)&i->type, sizeof(LevelEditorDrawModes));
		file.write((const char *)&i->coordX0, sizeof(unsigned int));
		file.write((const char *)&i->coordY0, sizeof(unsigned int));
		file.write((const char *)&i->coordX1, sizeof(unsigned int));
		file.write((const char *)&i->coordY1, sizeof(unsigned int));
	}
	file.close();
}

void Game::Update(DWORD tickCount, DWORD lastTickCount)
{
	int i, j;

	Update_LevelEditor(tickCount, lastTickCount);
	return;
}

unsigned int Game::TransformX(unsigned int x0)
{
	GlobalStatics globalStatics;
	if (x0 < currentPosX)
	{
		x0 = 0;
	}
	else
	{
		x0 -= currentPosX;
		if (x0 > globalStatics.worldX) x0 = globalStatics.worldX;
	}
	return x0;
}

unsigned int Game::TransformY(unsigned int y0)
{
	GlobalStatics globalStatics;
	if (y0 < currentPosY)
	{
		y0 = 0;
	}
	else
	{
		y0 -= currentPosY;
		if (y0 > globalStatics.worldY) y0 = globalStatics.worldY;
	}
	return y0;
}

void Game::Draw_LevelEditor(DWORD tickCount)
{
	GlobalStatics globalStatics;

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	for (auto const& i : level)
	{
		switch (i->type)
		{
		case Solid:
			glColor3f(1.0f, 0.8f, 0.2f);
			glBegin(GL_QUADS);
			glVertex2f(TransformX(i->coordX0), TransformY(i->coordY0));
			glVertex2f(TransformX(i->coordX1), TransformY(i->coordY0));
			glVertex2f(TransformX(i->coordX1), TransformY(i->coordY1));
			glVertex2f(TransformX(i->coordX0), TransformY(i->coordY1));
			glEnd();
			break;

		case Player:
			glColor3f(1.0f, 0.9f, 0.1f);
			glBegin(GL_QUADS);
			glVertex2f(TransformX(i->coordX0), TransformY(i->coordY0));
			glVertex2f(TransformX(i->coordX1), TransformY(i->coordY0));
			glVertex2f(TransformX(i->coordX1), TransformY(i->coordY1));
			glVertex2f(TransformX(i->coordX0), TransformY(i->coordY1));
			glEnd();
			break;

		case EnemyChar:
			glColor3f(0.8f, 0.9f, 0.4f);
			glBegin(GL_QUADS);
			glVertex2f(TransformX(i->coordX0), TransformY(i->coordY0));
			glVertex2f(TransformX(i->coordX1), TransformY(i->coordY0));
			glVertex2f(TransformX(i->coordX1), TransformY(i->coordY1));
			glVertex2f(TransformX(i->coordX0), TransformY(i->coordY1));
			glEnd();
			break;
		}
	}

	if (newElementActive)
	{
		switch (newElement->type)
		{
		case Delete:
			glColor3f(1.0f, 1.0f, 1.0f);
			glBegin(GL_LINE_LOOP);
			glVertex2f(newElement->coordX0, newElement->coordY0);
			glVertex2f(g_mouse->coordX, newElement->coordY0);
			glVertex2f(g_mouse->coordX, globalStatics.worldY - g_mouse->coordY);
			glVertex2f(newElement->coordX0, globalStatics.worldY - g_mouse->coordY);
			glEnd();
			break;

		case Solid:
			glColor3f(1.0f, 0.8f, 0.2f);
			glBegin(GL_LINE_LOOP);
			glVertex2f(newElement->coordX0, newElement->coordY0);
			glVertex2f(g_mouse->coordX, newElement->coordY0);
			glVertex2f(g_mouse->coordX, globalStatics.worldY - g_mouse->coordY);
			glVertex2f(newElement->coordX0, globalStatics.worldY - g_mouse->coordY);
			glEnd();
			break;

		case Player:
			glColor3f(1.0f, 0.9f, 0.1f);
			glBegin(GL_LINE_LOOP);
			glVertex2f(newElement->coordX0, newElement->coordY0);
			glVertex2f(g_mouse->coordX, newElement->coordY0);
			glVertex2f(g_mouse->coordX, globalStatics.worldY - g_mouse->coordY);
			glVertex2f(newElement->coordX0, globalStatics.worldY - g_mouse->coordY);
			glEnd();
			break;

		case EnemyChar:
			glColor3f(0.8f, 0.9f, 0.4f);
			glBegin(GL_LINE_LOOP);
			glVertex2f(newElement->coordX0, newElement->coordY0);
			glVertex2f(g_mouse->coordX, newElement->coordY0);
			glVertex2f(g_mouse->coordX, globalStatics.worldY - g_mouse->coordY);
			glVertex2f(newElement->coordX0, globalStatics.worldY - g_mouse->coordY);
			glEnd();
			break;
		}
	}
}

void Game::Draw(DWORD tickCount)
{
	Draw_LevelEditor(tickCount);
	return;
}

void Game::UpdateLives(bool generate = false)
{
}