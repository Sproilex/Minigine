#pragma once

#include <vector>

class GameObject;

struct SceneState{

public:
    bool test;
private:
    std::vector<GameObject> m_GameObject;
    
public:
    GameObject* InsertGameObject( GameObject&& object );
    GameObject* GetGameObject( std::size_t at );

};