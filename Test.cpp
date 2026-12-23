#include "Position.h"
#include "Graph.h"
#include "Rules.h"
#include "Board.h"
#include "Player.h"
#include "Bot.h"
#include <iostream>
void Bot_test(){
    try{
        EventDispatcher<StepEvent> sd;
        EventDispatcher<WallEvent> wd;
        Bot bot(sd, wd);
//chooseMove для игрока 1 в (4,1)
        Board b;
        Position step = bot.chooseMove(b);
        if (!step.isEqual(Position(4, 1))){
            std::cout << "1: ";
            throw ExceptionNoPath();
        }
//chooseMove для игрока 2 в (4,7)
        b.SwitchPlayer();
        step = bot.chooseMove(b);
        if (!step.isEqual(Position(4, 7))){
            std::cout << "2: ";
            throw ExceptionNoPath();
        }
//chooseAction не падает
        Board b2;
        bot.chooseAction(b2);
//ChooseWall находит стенку
        Board b3;
        b3.getPlayer(2).movePosition(Position(2, 3));
        Wall w(Position(0, 0), Orientation::Horizontal);
        if (!bot.chooseWall(b3, 1, 2, w)){
            std::cout << "3: ";
            throw ExceptionInvalidWall();
        }
        std::cout << "Bot: OK" << std::endl;
    }
    catch (const Exception& e){
        std::cout << e.error() << std::endl;
    }
}
void Position_test(){
    try{
        Position p(3,4);
        if(p.x < 0 || p.y < 0){
            throw ExceptionOutOfRange();
        }
        if (!p.isNeighbor(Position(3, 5))) {
            throw ExceptionNotNeighbor();
        }
        std::cout << "Position: OK" << std::endl;
    }
    catch(const Exception& e){
        std::cout << e.error() << std::endl;
    }  
}
void Player_test(){
    try{
        Player p(Position(4, 0), 8, 1);
        if (p.getId()!= 1){
            std::cout << "1: ";
            throw ExceptionIncorrectId();
        }
        if (p.getGoal()!= 8){
            std::cout << "2: ";
            throw ExceptionOutOfRange();
        }
        if (!p.getPosition().isEqual(Position(4, 0))){
            std::cout << "3: ";
            throw ExceptionOutOfRange();
        }

        p.movePosition(Position(4, 8));
        if (!p.getPosition().isEqual(Position(4, 8))){
            std::cout << "4: ";
            throw ExceptionOutOfRange();
        }

        if (!p.hasReachedGoal()){
            std::cout << "5: ";
            throw ExceptionOutOfRange();
        }

        p.movePosition(Position(4, 3));
        if (p.hasReachedGoal()){
            std::cout << "6: ";
            throw ExceptionOutOfRange();
        }

        std::cout << "Player: OK" << std::endl;
    }
    catch (const Exception& e){
        std::cout << e.error() << std::endl;
    }
}
void Graph_test(){
    try{
        Graph g;
        Position a(0,0);
        Position b(0,1);

        if(!g.hasEdge(a,b)){
            std::cout<<"1: ";
            throw ExceptionNoPath();
        }
        g.removeEdge(a,b);
        if (g.hasEdge(a,b)){
            std::cout<<"2: ";
            throw ExceptionNoPath();
        }
//установка стенки
        Graph g2;
        Wall w(Position(0,0), Orientation::Horizontal);
        g2.applyWall(w);
        if (g2.hasEdge(Position(0,0), Position(0,1))) {
            std::cout<<"1: ";
            throw ExceptionInvalidWall();
        }
        if (g2.hasEdge(Position(1,0), Position(1,1))) {
            std::cout<<"2: ";
            throw ExceptionInvalidWall();
        }
        if (!g2.hasEdge(Position(0, 0), Position(1, 0))) {
            std::cout<<"3: ";
            throw ExceptionInvalidWall();
            
        }
        std::cout << "Graph: OK" <<std::endl;

    }
    catch(const Exception& e){
        std::cout<< e.error() <<std::endl;
    }
}
void Board_test(){
    try{
        Board b;
//getPlayer
        if (b.getPlayer(1).getId()!= 1) {
            std::cout << "1: ";
            throw ExceptionIncorrectId();
        }
        if (b.getPlayer(2).getId()!= 2) {
            std::cout << "2: ";
            throw ExceptionIncorrectId();
        }
        const Player* p = b.getPlayerAtSquare(Position(4, 0));
        if (p == nullptr || p->getId() != 1){
            std::cout << "3: ";
            throw ExceptionOutOfRange();
        }
        if (b.getPlayerAtSquare(Position(0, 0))!= nullptr){
            std::cout << "4: ";
            throw ExceptionOutOfRange();
        }

        //до стен проход есть, стены нет
        if (b.GetWall(Position(4, 0), Position(4, 1))){
            throw ExceptionNoPath();
        }
        Wall w(Position(0, 0), Orientation::Horizontal);
        b.AddWall(w);
        if (b.getWalls().size()!= 1){
            throw ExceptionInvalidWall();
        }
        if (!b.GetWall(Position(0, 0), Position(0, 1))){
            throw ExceptionWallCollision();
        }

        //за границей -- должно бросить ExceptionOutOfRange
        bool thrown = false;
        try{
            Wall bad(Position(9, 0), Orientation::Horizontal);
            b.AddWall(bad);
        }
        catch (const ExceptionOutOfRange&){
            thrown = true;
        }
        if (!thrown){
            std::cout << "5: ";
            throw ExceptionOutOfRange();
        }

//SwitchPlayer
        int before = b.currentIndex();
        b.SwitchPlayer();
        if (b.currentIndex() == before){
            std::cout << "6: ";
            throw ExceptionOutOfRange();
        }

//MovePlayer
        b.MovePlayer(1, Position(4, 1));
        if (!b.getPlayer(1).getPosition().isEqual(Position(4, 1))) {
            std::cout << "7: ";
            throw ExceptionOutOfRange();
        }
        thrown = false;
        try{
            b.MovePlayer(1, Position(-1, 0));
        }
        catch (const ExceptionOutOfRange&){
            thrown = true;
        }
        if (!thrown){
            std::cout << "8: ";
            throw ExceptionOutOfRange();
        }

//getPlayer с неверным id
        thrown = false;
        try{
            b.getPlayer(3);
        }
        catch (const ExceptionIncorrectId&){
            thrown = true;
        }
        if (!thrown) {
            std::cout << "9: ";
            throw ExceptionOutOfRange();
        }

        std::cout << "Board: OK" << std::endl;
    }
    catch (const Exception& e) {
        std::cout << e.error() << std::endl;
    }
}

void Rules_test(){
    try{
        Graph g;
        if(!Rules::pathExists(g,Position(0,0),8)){
            std::cout<<"1: ";
            throw ExceptionNoPath();
        }
        Wall w(Position(0, 0), Orientation::Horizontal);
        g.applyWall(w);
        if (!Rules::pathExists(g, Position(0,0),8)) {
            std::cout<<"2: ";
            throw ExceptionNoPath();
        }
        Wall w1(Position(2, 1), Orientation::Horizontal);
        Wall w2(Position(4, 4), Orientation::Vertical);
        g.applyWall(w1);
        g.applyWall(w2);
        if (!Rules::pathExists(g, Position(0,0),8)) {
            std::cout<<"3: ";
            throw ExceptionNoPath();
        }
        
    

        Board b;
        b.getPlayer(2).movePosition(Position(4, 1));
        const Player& p1=b.getPlayer(1);
        if(!Rules::canMove(b,b.getGraph(),p1,Position(4,1))){
            std::cout<<"4: ";
            throw ExceptionNoPath();
        }
        Wall wJump(Position(4,1),Orientation::Horizontal);
        b.AddWall(wJump);
        if(Rules::canMove(b,b.getGraph(),p1,Position(4,1))){
            throw ExceptionWallCollision();
        }
        std::cout << "Rules: OK" <<std::endl;
    }
    catch(const Exception& e){
        std::cout<< e.error()<<std::endl;
    }

}
int main(){
    Position_test();
    Graph_test();
    Rules_test();
    Board_test();
    Player_test();
    Bot_test();
}