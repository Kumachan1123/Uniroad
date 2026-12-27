#include "pch.h"
#include "TitleScene.h"
#include <KumachiLib\BinaryFile\BinaryFile.h>
// 標準ライブラリ
#include <cassert>
#include <memory>
#include <vector>
#include <utility>
// DirectX
#include <DeviceResources.h>
#include <d3d11.h>
#include <SimpleMath.h>
// 外部ライブラリ
#include <Libraries/MyLib/DebugCamera.h>
#include <Libraries/MyLib/DebugString.h>
#include <Libraries/MyLib/GridFloor.h>
#include <Libraries/MyLib/InputManager.h>
#include <Libraries/MyLib/MemoryLeakDetector.h>
// 自作ヘッダーファイル
#include <Game\MyResources\MyResources.h>
#include "Game/Camera/FixedCamera/FixedCamera.h"
#include "Game/Camera/TPCamera/TPCamera.h"
#include "Game/Fade/Fade.h"
#include "KumachiLib/Math/KumachiLib.h"
#include <KumachiLib\BillboardSprite\BillboardSprite.h>
#include <Game\Player2D\Player2D.h>
#include <KumachiLib\CreateShader\CreateShader.h>
TitleScene::TitleScene(IScene::SceneID sceneID)
	: m_pTPCamera(nullptr) // 三人称カメラへのポインタ
	, m_debugCamera(nullptr) // デバッグカメラへのポインタ
	, m_projection() // 射影行列
	, m_view() // ビュー行列
	, m_isChangeScene(false) // シーン変更フラグ
	, m_nextSceneID(sceneID) // 次のシーンID
	, m_time(0.0f) // 経過時間
{}

TitleScene::~TitleScene()
{}

void TitleScene::Initialize()
{
	// カメラを生成して、ビュー・射影の準備を完了させる。
	CreateCamera();
}

void TitleScene::Update(float elapsedTime)
{}

void TitleScene::Render()
{}

void TitleScene::Finalize()
{}

IScene::SceneID TitleScene::GetNextSceneID() const
{
	return m_nextSceneID;
}

void TitleScene::CreateCamera()
{
	// DirectXの名前空間の使用
	using namespace DirectX;
	// SimpleMathの名前空間の使用
	using namespace DirectX::SimpleMath;
	// 出力サイズを取得する
	RECT rect = MyResources::Get().GetDeviceResources()->GetOutputSize();
	// 固定カメラを作成する
	m_pTPCamera = std::make_unique<TPCamera>();
	// 固定カメラを初期化する
	m_pTPCamera->Initialize((int)(rect.right), rect.bottom);
	// デバッグカメラを作成する
	m_debugCamera = std::make_unique<mylib::DebugCamera>();
	// デバッグカメラを初期化する
	m_debugCamera->Initialize(rect.right, rect.bottom);
	// 射影行列を作成する
	m_projection = SimpleMath::Matrix::CreatePerspectiveFieldOfView(
		XMConvertToRadians(FOV),// 視野角
		static_cast<float>(rect.right) / static_cast<float>(rect.bottom),// アスペクト比
		0.1f, 10000.0f);// ニアクリップ距離、ファークリップ距離
	// カメラに射影行列をセット
	m_pTPCamera->SetProjectionMatrix(m_projection);
}
