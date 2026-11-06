#include "ActiveScene.h"

#include "../Script/Viewer.h"

void ActiveScene::Begin(HWND WindowHandle)
{
	// 0. Viewr Manager Object
	Object* ViewerManager = new Object;
	ViewerManager->AddScript<Viewer>();

	AddObject(ViewerManager);

	// 1. BackGround
	Object* BackGroundObject = new Object;
	Transform* TransformComp = BackGroundObject->AddComponent<Transform>();
	Renderer* RenderComp = BackGroundObject->AddComponent<Renderer>();

	RenderComp->SetTexture(AssetManager::GetInstance().GetAsset<Texture2D>(L"BackGroundImage"));
	TransformComp->SetPosition(UMath::Vector2(640.f, 360.f));
	TransformComp->SetScale(UMath::Vector2(1280.f, 720.f));

	AddObject(BackGroundObject);

	// 4 Object
	// 1-1. BenchMark Resource Add Button
	Object* ResourceAddBtn = new Object;
	TransformComp = ResourceAddBtn->AddComponent<Transform>();
	Button* ButtonComp = ResourceAddBtn->AddComponent<Button>();

	ButtonComp->SetTexture(0, AssetManager::GetInstance().GetAsset<Texture2D>(L"Idle"));
	ButtonComp->SetTexture(1, AssetManager::GetInstance().GetAsset<Texture2D>(L"Selected"));
	ButtonComp->SetTexture(2, AssetManager::GetInstance().GetAsset<Texture2D>(L"Pressed"));

	ButtonComp->SetClickEvent([&]()
		{
			this->OpenFile();
		});

	TransformComp->SetPosition(UMath::Vector2(91.f, 124.f));
	TransformComp->SetScale(UMath::Vector2(152.f, 48.f));

	AddObject(ResourceAddBtn);

	Object* ResourceSummaryTitle = new Object;
	TransformComp = ResourceSummaryTitle->AddComponent<Transform>();
	RenderComp = ResourceSummaryTitle->AddComponent<Renderer>();

	TransformComp->SetPosition(UMath::Vector2(680.f, 100.f));
	TransformComp->SetScale(UMath::Vector2(950.f, 51.f));

	RenderComp->SetTexture(AssetManager::GetInstance().GetAsset<Texture2D>(L"BenchMarkViwerDashBoard2"));

	AddObject(ResourceSummaryTitle);

	Object* GraphBackGround = new Object;
	TransformComp = GraphBackGround->AddComponent<Transform>();
	RenderComp = GraphBackGround->AddComponent<Renderer>();

	TransformComp->SetPosition(UMath::Vector2(605.f, 280.f));
	TransformComp->SetScale(UMath::Vector2(800.f, 280.f));

	RenderComp->SetTexture(AssetManager::GetInstance().GetAsset<Texture2D>(L"BenchMarkViwerDashBoard2"));

	AddObject(GraphBackGround);
	
	Object* DetailBackGround = new Object;
	TransformComp = DetailBackGround->AddComponent<Transform>();
	RenderComp = DetailBackGround->AddComponent<Renderer>();

	TransformComp->SetPosition(UMath::Vector2(605.f, 550.f));
	TransformComp->SetScale(UMath::Vector2(800.f, 230.f));

	RenderComp->SetTexture(AssetManager::GetInstance().GetAsset<Texture2D>(L"BenchMarkViwerDashBoard2"));

	AddObject(DetailBackGround);

	Object* RankBoard = new Object;
	TransformComp = RankBoard->AddComponent<Transform>();
	RenderComp = RankBoard->AddComponent<Renderer>();

	TransformComp->SetPosition(UMath::Vector2(1130.f, 215.f));
	TransformComp->SetScale(UMath::Vector2(230.f, 150.f));

	RenderComp->SetTexture(AssetManager::GetInstance().GetAsset<Texture2D>(L"BenchMarkViwerDashBoard2"));

	AddObject(RankBoard);

	Object* ImproveMentRateBoard = new Object;
	TransformComp = ImproveMentRateBoard->AddComponent<Transform>();
	RenderComp = ImproveMentRateBoard->AddComponent<Renderer>();

	TransformComp->SetPosition(UMath::Vector2(1130.f, 365.f));
	TransformComp->SetScale(UMath::Vector2(230.f, 130.f));

	RenderComp->SetTexture(AssetManager::GetInstance().GetAsset<Texture2D>(L"BenchMarkViwerDashBoard2"));

	AddObject(ImproveMentRateBoard);

	Object* EnviromentBoard = new Object;
	TransformComp = EnviromentBoard->AddComponent<Transform>();
	RenderComp = EnviromentBoard->AddComponent<Renderer>();

	TransformComp->SetPosition(UMath::Vector2(1130.f, 530.f));
	TransformComp->SetScale(UMath::Vector2(230.f, 180.f));

	RenderComp->SetTexture(AssetManager::GetInstance().GetAsset<Texture2D>(L"BenchMarkViwerDashBoard2"));

	AddObject(EnviromentBoard);

	Scene::Begin(WindowHandle);
}

void ActiveScene::Update() 
{
	Scene::Update();
}

void ActiveScene::Render(HDC DeviceContext)
{
	Scene::Render(DeviceContext);
}

void ActiveScene::End() 
{
	Scene::End();
}