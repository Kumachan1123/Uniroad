#include "pch.h"
#include "ImageBase.h"
// 自作ヘッダーファイル
#include "Game/Screen/Screen.h"
#include "KumachiLib/Easing/Easing.h"
#include "KumachiLib/Animaiton/Animation.h"
#include "Image.h"
#include "Game/MyResources/MyResources.h"
#include "KumachiLib/math/KumachiLib.h"
/*
*	@brief コンストラクタ
*	@details 画像ベースクラスのコンストラクタ
*	@param なし
*	@return なし
*/
ImageBase::ImageBase()
	: m_pImage(std::make_unique<Image>()) // 画像へのポインタ
	, m_position(DirectX::SimpleMath::Vector2(0.f, 0.f)) // ロゴの位置
	, m_size(DirectX::SimpleMath::Vector2(1.0f, 1.0f)) // ロゴのサイズ
	, m_frameRows(1) // 画像の行数
	, m_frameCols(1) // 画像の列数
{}
/*
*	@brief デストラクタ
*	@details 画像ベースクラスのデストラクタ
*	@param なし
*	@return なし
*/
ImageBase::~ImageBase()
{}
/*
*	@brief 初期化
*	@details 画像ベースクラスの初期化を行う
*	@param width ウィンドウの幅
*	@param height ウィンドウの高さ
*	@return なし
*/
void ImageBase::Initialize(int width, int height)
{
	// アニメーションクラスを作成
	m_pAnimation = std::make_unique<Animation>();
	// 画像を作成
	m_pImage = std::make_unique<Image>();
	// 頂点シェーダーのパスを渡す
	m_pImage->SetVertexShaderFilePath("Resources/Shaders/Counter/VS_Counter.cso");
	// ピクセルシェーダーのパスを渡す
	m_pImage->SetPixelShaderFilePath("Resources/Shaders/Counter/PS_Counter.cso");
	// 画像を設定
	const auto& pTexture = MyResources::Get().GetTextureManager()->GetTexture("Yaju");
	m_pImage->SetTexture(pTexture);
	// シェーダーバッファサイズを設定
	m_pImage->SetShaderBufferSize(sizeof(SpriteSheetBuffer));
	// 画像の初期化
	m_pImage->Initialize(width, height);

	// アニメーションシーケンスを作成
	CreateAnimationSequence();
	// シェーダーリソースビューから画像のサイズを取得
	auto texSize = KumachiLib::GetTextureSize(pTexture);
	// 画像のサイズを基に0~1の範囲に正規化する(width基準でアス比を計算）
		// 矩形を設定
	// 位置を設定
	m_logoRect.position = POSITION;
	DirectX::SimpleMath::Vector2 textureSize = {
		static_cast<float>(texSize.value().first),
		static_cast<float>(texSize.value().second) };
	DirectX::SimpleMath::Vector2 normalizedSize = {
		textureSize.x / textureSize.y,
		1.0f };
	// サイズを設定
	m_logoRect.size = normalizedSize * 0.3f;

}
/*
*	@brief 更新
*	@details 画像ベースクラスの更新を行う
*	@param elapsedTime 経過時間
*	@return なし
*/
void ImageBase::Update(float elapsedTime)
{
	// アニメーションを更新
	m_pAnimation->Update(elapsedTime);
	// 定数バッファを更新
	UpdateConstantBuffer();
}
/*
*	@brief 画像を表示
*	@details 画像ベースの画像を表示する
*	@param なし
*	@return なし
*/
void ImageBase::Render()
{
	// 画像を描画
	m_pImage->DrawQuadWithBuffer(m_logoRect, m_spriteSheetBuffer);
}
/*
*	@brief アニメーションシーケンスを作成
*	@details 画像ベースのアニメーションシーケンスを作成する
*	@param なし
*	@return なし
*/
void ImageBase::CreateAnimationSequence()
{
	//// SimpleMathの名前空間の使用
	//using namespace DirectX::SimpleMath;
	//// フェーズ0: 拡大
	//m_pAnimation->CreateAnimationSequence({
	//		ENLARGE_DURATION,// 拡大にかける秒数
	//		[this](float t) {
	//		//// 効果音を再生
	//		//MyResources::Get().GetAudioManager()->PlaySound("ImageBase", MyResources::Get().GetSettingManager()->GetSEVolume());
	//		// 進行度を計算
	//		float easing = Easing::EaseOutBack(t);
	//		// 中央固定、サイズだけイージング補間
	//		m_logoRect.position = CENTER_POS;
	//		// サイズをイージング補間
	//		m_logoRect.size = Vector2::Lerp(Vector2::Zero, ENLARGE_SIZE, easing);
	//} });
	//// フェーズ1: 待機
	//m_pAnimation->CreateAnimationSequence({
	//		2.0f,// 待機時間
	//		[this](float) {
	//		// 0で動かした場所とサイズで固定
	//		m_logoRect.position = CENTER_POS;
	//		m_logoRect.size = ENLARGE_SIZE;
	//} });
	//// フェーズ2: 移動縮小
	//m_pAnimation->CreateAnimationSequence({
	//		SHRINK_MOVE_DURATION, // 移動・縮小にかける秒数
	//		[this](float t) {
	//		// 進行度を計算
	//		float easing = Easing::EaseInOutCubic(t);
	//		// 左上に移動しつつ縮小
	//		m_logoRect.position = Vector2::Lerp(CENTER_POS, POSITION, easing);
	//		// サイズをイージング補間
	//		m_logoRect.size = Vector2::Lerp(ENLARGE_SIZE, SIZE, easing);
	//} });
	//// フェーズ3:静止
	//m_pAnimation->CreateAnimationSequence({
	//		0.0f, // 無限
	//		[this](float) {
	//		// 最終静止位置とサイズに設定
	//		m_logoRect.position = POSITION;
	//		m_logoRect.size = SIZE;
	//} });
	//// フェーズ4: 移動
	//m_pAnimation->CreateAnimationSequence({
	//		0.5f, // 移動・縮小にかける秒数
	//		[this](float t) {
	//		// 進行度を計算
	//		float easing = Easing::EaseInOutCubic(t);
	//		// 左上に移動しつつ縮小
	//		m_logoRect.position = Vector2::Lerp(POSITION, EXIT_OFFSET + POSITION, easing);
	//} });
	//// 最終静止フェーズ
	//m_pAnimation->CreateAnimationSequence({
	//		0.0f, // 無限
	//		[this](float) {
	//		// 最終静止位置とサイズに設定
	//		m_logoRect.position = EXIT_OFFSET + POSITION;
	//		m_logoRect.size = SIZE;
	//} });
}
/*
*	@brief 定数バッファを更新
*	@details タイトルロゴの定数バッファを更新する
*	@param なし
*	@return なし
*/
void ImageBase::UpdateConstantBuffer()
{
	// SimpleMathの名前空間を使用
	using namespace DirectX::SimpleMath;
	// 定数バッファを更新
	// ワールド行列を単位行列に設定
	m_spriteSheetBuffer.matWorld = Matrix::Identity;
	// ビュー行列を単位行列に設定
	m_spriteSheetBuffer.matView = Matrix::Identity;
	// プロジェクション行列を単位行列に設定
	m_spriteSheetBuffer.matProj = Matrix::Identity;
	// アニメーションのコマを設定
	m_spriteSheetBuffer.count = Vector4(0.0f);
	// 高さを設定
	m_spriteSheetBuffer.height = Vector4((float)(m_frameRows));
	// 幅を設定
	m_spriteSheetBuffer.width = Vector4((float)(m_frameCols));
}
void ImageBase::AdvanceAnimation()
{
	m_pAnimation->AdvanceSequence();
}