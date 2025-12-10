#include "game.h"
#include <random>

Game::Game()
{
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    gameOver = false;
}

Block Game::GetRandomBlock()
{
    if(blocks.empty())
    {
        blocks = GetAllBlocks();
    }
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

std::vector<Block> Game::GetAllBlocks()
{
    return {IBlock(), JBlock(), OBlock(), ZBlock(), SBlock(), TBlock(), LBlock()};
}

void Game::Draw()
{
    grid.Draw();
    currentBlock.Draw();
}

void Game::HandleInput()
{
    int keyPressed = GetKeyPressed();
    if(gameOver && keyPressed != 0)
    {
        gameOver = false;
        Reset();
    }
    switch(keyPressed)
    {
        case KEY_LEFT:
        MoveBlockLeft();
        if(IsBlockOutside() || Blockfits() == false)
        {
            currentBlock.Move(0,1);
        }
        break;

        case KEY_RIGHT:
        MoveBlockRight();
        if(IsBlockOutside() || Blockfits() == false)
        {
            currentBlock.Move(0,-1);
        }
        break;

        case KEY_DOWN:
        MoveBlockDown();
        break;
        
        case KEY_UP:
        RotateBlockCW();
        break;
    }
}

void Game::MoveBlockLeft()
{
    currentBlock.Move(0,-1);
}

void Game::MoveBlockRight()
{
    currentBlock.Move(0,1);
}

void Game::MoveBlockDown()
{
    currentBlock.Move(1,0);
    if(IsBlockOutside() || Blockfits() == false)
        {
            currentBlock.Move(-1,0);
            LockBlock();
        }
}


void Game::RotateBlockCW()
{
    currentBlock.Rotate();
    if(IsBlockOutside())
    {
        currentBlock.UndoRotation();
    }
}

bool Game::IsBlockOutside()
{
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for(Position item: tiles)
    {
        if(grid.IsCellOutside(item.row, item.column))
        {
            return true;
        }
    }
    return false;
}

void Game::LockBlock()
{
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for(Position item: tiles)
    {
        grid.grid[item.row][item.column] = currentBlock.id;
    }
    currentBlock = nextBlock;
    if (Blockfits() == false)
    {
        gameOver = true;
    }
    nextBlock = GetRandomBlock();
    grid.ClearFullRows();
}

bool Game::Blockfits()
{
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for(Position item: tiles)
    {
        if(grid.IsCellEmpty(item.row, item.column) == false)
        {
            return false;
        }
    }
    return true;
}

void Game::Reset()
{
    grid.Initialize();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
}
