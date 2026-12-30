#pragma once

#include <vector>
#include <memory>

class GameObject;
class Scene;

struct SceneState{

public:
    bool test;
private:
    std::vector<std::unique_ptr<GameObject>> m_GameObject;
    
public:
    GameObject* InsertGameObject( GameObject&& object );
    bool LoadIntoScene( Scene& target );

};