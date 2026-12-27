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
#include <KumachiLib\Image\ImageBase.h>
#include <KumachiLib\Button\ButtonBase.h>
#include "Game/Screen/Screen.h"
namespace
{
}
TitleScene::TitleScene(IScene::SceneID sceneID)
	: m_pTPCamera(nullptr) // 三人称カメラへのポインタ
	, m_debugCamera(nullptr) // デバッグカメラへのポインタ
	, m_projection() // 射影行列
	, m_view() // ビュー行列
	, m_isChangeScene(false) // シーン変更フラグ
	, m_nextSceneID(IScene::SceneID::None) // 次のシーンID
	, m_time(0.0f) // 経過時間
{}

TitleScene::~TitleScene()
{}

void TitleScene::Initialize()
{
	// カメラを生成して、ビュー・射影の準備を完了させる。
	CreateCamera();
	// 画像を作成する
	m_pImage = std::make_unique<ImageBase>();
	m_pButton = std::make_unique<ButtonBase>();
	// 画像を初期化する
	// ビュー・射影行列の幅と高さを渡す
	// デバイスリソースを取得
	const auto deviceResources = MyResources::Get().GetDeviceResources();
	m_pImage->Initialize(deviceResources->GetOutputSize().right, deviceResources->GetOutputSize().bottom);
	m_pButton->Initialize(deviceResources->GetOutputSize().right, deviceResources->GetOutputSize().bottom);
}

void TitleScene::Update(float elapsedTime)
{
	// デバッグカメラを更新する
	m_debugCamera->Update(MyResources::Get().GetInputManager());
	// ビュー行列を取得
	m_view = m_debugCamera->GetViewMatrix();
	m_pImage->Update(elapsedTime);
	m_pButton->Update(elapsedTime);
}

void TitleScene::Render()
{
	m_pImage->Render();
	m_pButton->Render();
}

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
