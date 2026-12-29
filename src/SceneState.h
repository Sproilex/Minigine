#pragma once

#include <vector>

class GameObject;

struct SceneState{

public:
    bool test;
private:
    std::vector<GameObject> m_GameObject;
    
public:
    int InsertGameObject( GameObject&& object );

};