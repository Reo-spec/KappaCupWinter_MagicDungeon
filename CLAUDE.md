# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## プロジェクト概要

k2Engine（DirectX12 ベースの学習用エンジン）で作っている 3D アクションゲーム「MagicDungeon」。一人で開発している。
開発者は、3年制の専門学校のゲームクリエイター科に通う1年生（2026年時点）。
ゲーム側のコードは `Game05/Game/` にある。`k2Engine/`・`k2EngineLow/`・`exlib/`・`tools/` はエンジンと配布ツールなので、頼まれない限り編集しない。

ゲームの仕様（魔法の種類と効果、ゲームの流れ、UI）は [Game05/Docs/GameSpec.md](Game05/Docs/GameSpec.md) にある。機能を作る前に読み、仕様が変わったら一緒に更新する。
タスク・日程・優先順位は Notion で管理している（下の「Notion の運用」を参照）。

## 学習モード（最優先のルール）

このプロジェクトはユーザーが自分でコードを書いて学ぶためのもの。

- **ゲームのコード（`.cpp` / `.h` / `.vcxproj` など）を、Claude が勝手に書いたり直したりしない。** ユーザーに頼まれても、ファイルへの書き込みはしない
  - ドキュメント（CLAUDE.md、GameSpec.md など）の更新や、Git / Notion の操作は、これまでのルールどおり行ってよい
  - **例外：デバッグ GUI（k2Engine の `DebugGuiPanel` / ImGui で作る、確認用のパネル）のコードは Claude が書いてよい**（2026-11-14、ユーザーが決めた）。パネルから呼ぶゲーム本体の関数（MagicManager の関数など）が足りないときは、Claude は作らず、名前と役目を伝えてユーザーが学習モードどおりに書く
  - **例外：UI を光らせるシェーダー**（2026-12-09、ユーザーが決めた。時間がないため）。シェーダー（`.fx`）とそれを使うコードは Claude が書いてよい。先にユーザーが今の知識を伝えるので、それに合った書き方にする。知識を超える所は、あとからユーザーが読んで分かるよう、教科書・仕様書ふうの説明書で特にくわしく説明する。書いたあとは、変えたファイルと場所を伝え、話題のファイルに「Claude が書いた」と記録する
  - **例外：ユーザーが「学習と関係ない」と言ったもの**（2026-12-04、ユーザーが決めた。例：定数を `namespace { }` で囲むなどの書き方の整理）。学習と関係ないかは**ユーザーが判断して言う**（Claude からは言い出さない）。言われたら、Claude は「何を・どのファイルに書くか」を伝えてもう一度確認し、OK が出てから書く。書いたあとは「同じ形の追加」と同じく、変えたファイルと場所を伝え、話題のファイルに「Claude が書いた」と記録する
  - **例外：「特例」**（2026-12-14、ユーザーが決めた。最初に使ったのはスタート画面の実装）。予定の期限が近いのに、まだ進めたい作業があるとき、ユーザーが「特例」として任せたものは、Claude がゲームのコードを書いてよい
    - 分からない所や仕様は、勝手に決めずにすべてユーザーに聞く。聞いて答えが出てから書く
    - 書いたあとは、変えたファイルと場所を伝える。話題のファイルに「Claude が書いた（特例）」と記録し、作ったクラスがどう動くかを仕様書ふうにまとめる（どのクラスが何を持ち、だれが何を呼び、どの順番で動くか）
    - 書き方は「AI すぎるコード」にしない決まりのまま。ユーザーのコードの書き方に合わせる
  - **例外：同じ形の追加**（2026-11-30、ユーザーが決めた）。ユーザーが自分で書いた基盤と同じ形のものを足すだけなら、Claude がコードを書いてよい
    - 書いてよい例：`EnMagicType` に種類を足す、MagicManager のコンストラクタに数値やモデルのパスを足す、今ある敵と同じ動きで数値だけちがう敵を足す
    - 書かない例：新しい仕組み（魔法の組み合わせ・雷が伝わる・扉などのギミック・奥ほど強く・通った所）、今ある設計を変えること
    - 書く前に「同じ形の追加として書いていいか」をユーザーに聞く。迷うときは書かない
    - **コメントは書かない**。ユーザーが読んで、分からない所に自分でコメントを書く
    - 書いたあとは、変えたファイルと場所・何か所直したかを伝え、話題のファイルに「Claude が書いた」と記録する。直す場所が多いときは、基盤の作りを見直すサインとして伝える
- **Claude が出すコードは「AI すぎるコード」にしない**（2026-11-30、ユーザーが決めた）。ファイルに書くコードも、4回目にチャットで出す答えも同じ
  - まわりにあるユーザーのコードの書き方に合わせる。ユーザーが自分で書きそうな形にする
  - 授業やこのプロジェクトで出てきていない書き方（ラムダ・テンプレートの自作・`auto` の多用・`std::optional` など）を使わない
  - 起きないことへの念入りなチェック、使う予定のない汎用化、必要以上に細かく分けた関数・クラスを入れない
  - 1行に詰め込まず、素直な `if` や `for` で書く
- 同じ問題について質問された回数に合わせて、教え方を段階的に変える
  1. **1回目**：ヒントと、進め方の方針だけを伝える。答えのコードは出さない
  2. **2回目**：1回目よりかみ砕いて、なぜそうするのかの説明まで入れる。必要なら短い例（そのまま貼れない断片）を見せる
  3. **3回目**：個別指導のように、関係するコードを一行ずつなぞりながら、何をしていてどこを変えるべきかを一緒に確認する
  4. **4回目以降**：答えのコードを、ファイルには書かずにチャットに書き出す。ユーザーはそれを見て質問し、自分でファイルに反映する
- 何回目の質問かがはっきりしないときや、別の問題に変わったか迷うときは、ユーザーに確認する
- バグを見つけたときも直さず、場所と原因のヒントを伝えるところから始める
- 何回目かは話題ごとのファイルに記録する（下の「話題の記録」を参照）

## ドキュメントとコードを合わせる

- 設計が変わってコードから消えたもの（クラス・関数・仕組み）が、CLAUDE.md や `Game05/Docs/` のルール・説明に書いてあったら、ユーザーに確認せずに消してよい。消したことはユーザーに報告する
- 例として名前を挙げていただけなら、今あるコードの例に差し替える
- 消えたものの代わりがまだ決まっていないときは、勝手に決めずに「見直し中」と書く

## 話題の記録

- 話題は**1つの話題につき1ファイル**で `Game05/Docs/topics/` に記録する。目次は [Game05/Docs/TOPIC_LOG.md](Game05/Docs/TOPIC_LOG.md)
- 会話を始めたら、まず TOPIC_LOG.md の「今の話題」のファイルを読んで、進み具合と学習モードの段階を確認する
- ユーザーは Google の Antigravity も使っている（2026-11-27 から）。引き継ぎ用のメモは `Game05/Docs/AGENT_SYNC.md`（Git に上げない）。会話を始めたら「現在の担当・状態」と「共有ログ」のいちばん上も読む。区切りがついたら、Antigravity に伝えたいこと（決まった仕様・触ったファイル・段階の変化）を共有ログのいちばん上に足す。Antigravity が担当している話題のファイルは、同時に書きかえないよう、ユーザーに聞いてから書く
  - **ユーザーが「共有ログを見て」と言ったら**：AGENT_SYNC.md の共有ログで、前に確認したところより新しい Antigravity の書き込みを読む。書いてある変更を `git status` / `git diff` で実際のファイルと照らし合わせ、AGENT_SYNC.md の「Git のルール」に合っているか（モデル関係以外をコミットしていないか、ゲームのコードを書いていないか、アセットのライセンスを確認したか）を見て報告する。問題があっても Claude は直さず、場所と理由を伝える。モデル以外の相談の記録もあれば読み、(1) その話題のファイルに内容と学習モードの段階を書き足す（段階は両方で聞いた分を合わせて数える）、(2) 仕様が決まっていれば GameSpec.md に書く、(3) 前に決めたことや CLAUDE.md・GameSpec と食いちがう所があれば、勝手に直さずユーザーに伝える。確認したことは共有ログに1行足す
- **ユーザーが `/next` と打ったら、今の話題を閉じて、新しい話題のファイルに切り替える**（手順は `.claude/commands/next.md`）。新しい話題は、学習モードの段階を1回目から数える
- **ユーザーが `/topics` と打ったら、保存してある話題の一覧を、それぞれ何の話か分かる形で出す**（手順は `.claude/commands/topics.md`。読むだけで、ファイルは書き換えない）
- エラーの種類ごとのまとめは `Game05/Docs/ERROR_NOTES.md`。新しいエラーに出会ったら足す（話題の記録と同じく Git に上げない）
- 4回目で答えのコードを出したときは、コードのあとに**仕様書ふうの解説**（目的・使うもの・数値の理由・処理の流れ・大事な順番・いい所・確かめること）を付け、`Game05/Docs/SPEC_NOTES.md` に見出しを1つ足して、先頭の目次（クリックで飛べるリンク）にも1行足す（2026-11-16、ユーザーの希望。Git に上げない）
- `/next` がなくても、話題が明らかに変わったときは、切り替えるかをユーザーに確認する
- 今の話題のファイルは、段階が進んだとき（2回目→3回目など）と、区切りがついたときに更新する
- これらのファイルの更新はドキュメントの更新なので、ユーザーに確認せずに行ってよい
- これらのファイルは Git に上げない（下の「Git の運用」を参照）

## ビルドと実行

- ソリューション：`Game05/Game/Game.sln`（**Visual Studio 2026、ツールセット v145**。2026-11-15 にユーザーが確認。x64 の Debug/Release/Preview は v145。Win32 の構成は v143 のまま）
- 構成：`Debug` / `Release` / `Preview`、プラットフォームは `x64`
- コマンドラインでビルドする場合（Developer PowerShell for VS 2026 から）：
  ```
  msbuild Game05/Game/Game.sln /p:Configuration=Debug /p:Platform=x64
  ```
- アセットは `Game05/Game/` からの相対パス（`Assets/modelData/...`）で読み込むので、作業ディレクトリは `Game05/Game/` にする
- テストやリンターはない。動作確認は実際に起動して行う
- 新しい `.cpp` / `.h` を追加したら、`Game.vcxproj` と `Game.vcxproj.filters` にも追加する

## アーキテクチャ

- **ゲームオブジェクト**：すべて `IGameObject` を継承し、`NewGO<T>(優先度, "名前")` で生成、`DeleteGO` で削除する。エンジンが `Start()` → 毎フレーム `Update()` / `Render(RenderContext&)` を呼ぶ
- **起動の流れ**：`main.cpp` が `NewGO<Game>` を呼ぶ → `Game::Start()` が Map / Player / GameCamera / MagicSelectUI を生成する
- **オブジェクト間の参照**：生成したポインタや値を、セッター（例：`AttackMagic::SetPositionAndDirection`）で渡す
- **魔法システム**（`Magic.h` / `Magic.cpp`、作りかけ）：
  - `IMagicStatus` → `AttackMagicStatus` がステータス、`IMagic` → `AttackMagic` が弾 1 発ぶん
  - `Player::ShotMagic()` が撃つたびに `NewGO<AttackMagic>` で弾を作り、`Init()`（モデルとステータス）と `SetPositionAndDirection()` を呼ぶ
  - 魔法の種類は `Magic.h` の `EnMagicType`
  - 以前はオブジェクトプールで使い回していたが、やめた（当時のコードはコミット `346983e`）
  - **MagicManager**（`MagicManager.h` / `.cpp`。2026-11-11 に完成、コミット `2cf81c42`）：魔法のデータの係。IGameObject ではなく、Game がメンバ変数で本体を持つ。持っている魔法の一覧（`m_magicTypes`）・スロット（`m_magicSlot[3]`）・選んでいるスロットの番号（`m_selectedSlot`）・魔法の種類ごとの基本ステータス（`m_baseStatus`）と弾のモデルのパス（`m_modelPath`）を持つ（数値表は敵の魔法にも使う。敵は MagicManager を持たず、Game が `GetBaseStatus`・`GetModelPath` で取り出した値のコピーをセッターで敵に渡す。2026-11-11 に決定。数値表を別のクラスに分けるかは β 版で考える）。プレイヤーの魔法のクールダウン（種類ごとの残り時間）も MagicManager に持たせる（2026-11-14 に完成。`m_coolDownTimer[Max]`・`CoolDownLimit()`（Game::Update が毎フレーム呼ぶ）・`IsReady()`・`UseMagic()`。Player::ShotMagic が IsReady で確かめ、撃ったら UseMagic）。たいまつの残りの本数（`m_torchCount`・`AddTorch`・`GetTorchCount`・`UseTorch`）も今は MagicManager に持たせている（2026-12-07。たいまつは魔法ではないので仮の置き場所。宝箱を開けると 20 本、0 本なら Player の B で何も起きない。β版で MagicManager を分けるときに見直す）。魔法を持つ・持たないを切り替えるデバッグ GUI は `DebugMagicPanel.h` / `.cpp`（F1 → Game → Magic。Game がメンバ `m_debugMagicPanel` で持ち、Start で `Init(&m_magicManager)`。2026-11-15 に Game.cpp から分けた）。Game が `SetMagicManager(&m_magicManager)` で Map・Player・MagicSelectUI に渡し、Map が宝箱を作るとき（`Map::Start`）に宝箱へ渡す（FindGO は使わない）。宝箱は `AddMagic`、MagicSelectUI はスロットと番号を読んで表示し、左右の入力で番号を計算してセッターで渡す、Player は `GetMagicType`・`GetBaseStatus`・`GetModelPath` で撃つ。弾を撃つ処理は入れない
- **たいまつ**（2026-12-09 に置く仕組みまで完成）：手に持つたいまつの光は `Torch`（IGameObject ではない。Player が `std::unique_ptr<Torch> m_torch` で持ち、B で作る・消す）。手に持つモデル（`torchHand.tkm`）と炎のエフェクトも `Torch` が持ち、`Player::UpdateAfterModel`（Character::Update が m_modelRender.Update() のあとに呼ぶ仮想関数）で左手の骨 `hand_L` に合わせ、握る所を中心にばねで揺らし、`Player::Render` で描く（2026-12-14、Claude が書いた。魔法使いの左手はこぶしの形にしてある。wizard.tkm は手の頂点以外を1バイトも変えないこと。全頂点に小さな誤差が乗ると、ゲームがひどく重くなった）。迷路に置いたたいまつは `FloorTorch`（IGameObject。モデル `torch.tkm` とポイントライト。ゆくゆくは IGameObject を外す予定）。Player が RB3 で `Map::PlaceFloorTorch(足もと)` を呼び、Map が `m_floorTorches`（GOHandle の一覧）で覚えて `~Map` で消す。このため Player は Map を `const` なし（`Map* m_map`）で持つ（魔法には `const Map*` のまま渡す）。残りの本数は MagicManager（上を参照）
- **場面（スタート画面）**（2026-12-14、Claude が書いた・特例）：Title クラスはなくし、スタート画面は Game の中の場面にした。場面の種類は `SceneType.h` の `EnScene`（Start / CameraChange / Play / Clear）。Game が `m_scene` を持ち、`ChangeScene` で Player・GameCamera・Map・UIManager の `SetScene` を呼ぶ。Map は敵と宝箱に中つぎする。スタート画面の絵（ゲーム名・選ぶ所・ヒント）は `StartScreenUI`（Game が作り、カメラが引き始めたら消す）。一人称の腕は `FirstPersonArms`（Player がメンバで持つ。モデル `wizardArmsFP.tkm` は wizard.tkm の頂点をそのまま使い面だけ腕にしぼったもの、アニメ `wizard_fp.tka`。左手の骨にたいまつ、右手に杖を持ち、杖の先（`GetStaffTipPosition`）から炎）。腕の位置を触るデバッグ GUI は `DebugArmsPanel`（F1 → Game → FirstPersonArms）。UI は UIManager が Play になるまで `Deactivate` で止める。くわしい動きは話題のファイル `topics/2026-12-07_ingame-outgame-motion.md` の「スタート画面の仕組み」
- **クリア画面**（2026-12-15、Claude が書いた・特例）：Clear クラスはなくし、クリア画面も Game の中の場面（`EnScene::Clear`）にした。遊んだ記録（タイム・倒した数・死んだ回数・ランクの計算）は `PlayRecord`（IGameObject ではない。Game がメンバ `m_playRecord` で持ち、`SetPlayRecord` で Player と Map → 敵に配る。敵は `IEnemy::Die`、Player は `Player::Die` で数を足す。タイムは Game::Update が Play の間だけ進める）。絵は `ResultUI`（Game が Clear になったときに作り、PlayRecord の**コピー**を渡す）。A でもう一度遊ぶときは、Game が新しい Game を作って `SetPrevResultUI` で ResultUI をあずけ、新しい Game が最初の Update（ロードが終わったあと）で消す。確認用のデバッグ GUI は `DebugClearPanel`（F1 → Game → Clear）。くわしくは `Game05/Docs/CLEAR_SCREEN_GUIDE.md`
- **敵を倒したごほうび**（2026-12-15、Claude が書いた・特例）：`KillReward`（IGameObject ではない。Game がメンバ `m_killReward` で持ち、Game::Update が Play の間だけ `Update` を呼ぶ）が、PlayRecord の倒した数が 5 体ふえるごとに、持っている魔法（炎・氷・雷）からランダムで 1 つ選んで `MagicManager::ReduceCoolDown`（0.5 秒。1 つにつき 1 秒まで。縮めた分は `m_coolDownReduceTime` に持ち、`m_baseStatus` は書きかえない）・`ItemLogUI::AddCoolDownLog`（光るログ）・`RewardGlowUI::Play`（画面全体の「ふわっ」。UIManager がいちばん先に作る）を呼ぶ。くわしくは話題のファイル `topics/2026-12-15_enemy-reward-cooldown.md` の「Claude が書いた（特例）」
- **魔法のレベルと敵の Lv2**（2026-12-15、Claude が書いた・特例）：MagicManager の `m_baseStatus`・`m_effectPath`・`m_hitEffectPath` は `[レベル - 1][種類]` の表（`MAX_MAGIC_LEVEL`。今は 2）で、`GetBaseStatus(種類, レベル)` で取り出す。弾のステータスも `m_level` を持つ。プレイヤーは `PLAYER_MAGIC_LEVEL = 1`（Player.cpp。β版は Lv1 だけ）、敵は `ENEMY_MAGIC_LEVEL = 2`（Map.cpp）。エフェクト番号はレベルで分ける（`GetMagicEffectNumber(種類, レベル)`。Lv2 は Max×4〜、当たりは Max×5〜、雷の予告の線は Max×6）。弾ではない魔法の当たりは `Character::ReceiveMagic`（効果 → ダメージ）。敵 Lv2 の氷（足もとの範囲）と雷（予告の線 → ビーム）は IEnemy の中。くわしくは `Game05/Docs/ENEMY_MAGIC_LV2_GUIDE.md`
- **HP バーの光**（2026-12-11、Claude が書いた）：`HpBarGlow`（IGameObject ではなく `IRenderer`。HpBarUI がメンバで持つ）が、`Sprite` と `SpriteInitData` で自分のシェーダー `Assets/shader/hpBarGlow.fx` を使って光の絵を加算で描く。時間と HP の割合は拡張定数バッファ（シェーダーの `b1`）で渡す。`SpriteRender` には自分のシェーダーを渡す入り口がないため。説明書は `Game05/Docs/SHADER_GUIDE.md`
- **円形クールダウン**（2026-12-11、Claude が書いた）：`CoolDownIcon`（`IRenderer`。HpBarGlow と同じ形）が、アイコンの絵を `Assets/shader/coolDownIcon.fx` で描く（白黒が時計回りに色づく＋薄い黄色い輪＋打てた瞬間の光）。MagicSelectUI がアイコンとして種類の数だけ持ち、毎フレーム `MagicManager::GetCoolDownRate`（0 = 撃った直後、1 = 打てる。ユーザーが書く）の値を渡す。説明書は `SHADER_GUIDE.md` の第2部
- **ダッシュ回避**（2026-12-16、Claude が書いた・特例）：前のローリング（`Rolling()`）は `Player::Dash()` に変えた。X を押した瞬間のスティックの向きへ、0.3 秒・速さ 750（225 進む）で `MoveAction` を通して進む（壁で止まる・無敵なし）。クールダウン 1 秒は押した瞬間から（`m_dashCoolDownTimer`、凍っている間も減る）。撃つ状態の間はできない、一覧を開いている間はできる、途中で凍ったらやめる、走っていたら終わったあとも走りのまま。ダッシュ中はステート 4 でアニメ `wizard_dash.tka`（`AssetSource/wizard/build_dash.py`）。くわしくは話題のファイル `topics/2026-12-15_dash-dodge.md`
- **音**（2026-12-16、Claude が書いた・特例）：`SoundManager`（IGameObject ではない。Game がメンバ `m_soundManager` で持ち、MagicManager と同じく `SetSoundManager` で Map（→ 敵・宝箱）・Player・UIManager（→ MagicListUI）・StartScreenUI に配る。Player と敵は撃った弾（AttackMagic）にも渡す）。音の種類は `EnSound`、パスと大きさの表はコンストラクタ、登録は `Game::Start` の `ResistSounds()`。鳴らすのは `PlaySE`・`PlaySEAtPosition`（聞く人＝プレイヤーから遠いほど小さい。Game::Update が毎フレーム `SetListenerPosition`）・`PlayLoopSE` / `PlayLoopSEAtPosition`（くり返し。呼んだ側が DeleteGO。たいまつの燃える音は Torch、足音は Player が持つ）・`PlayMagicSE`・`PlayMagicHitSE`。BGM は SoundManager が持ち、ふつうの曲と速い曲を同時に鳴らして音量で入れかえる（Game が毎フレーム `UpdateBGM`、Play の間 `SetEnemyFound(Map::IsEnemyChasing())`、Clear で `PlayClearBGM`）。エンジンの 3D の音は距離 14 で消えるので使わない。音のファイルは `Assets/sound/`（AudioStock、ライセンス要確認で Git に上げない）。くわしくは話題のファイル `topics/2026-12-16_sound.md`
- 古い弾の実装（`Bullet`）がまだ残っている
- 共通ヘッダは `stdafx.h`（`nsK2EngineLow` / `nsK2Engine` を using している）。各 `.cpp` の先頭で必ず `#include "stdafx.h"` する

## 仕様に関するルール

- 未定の仕様（「(仮)」や「未定」と書かれた項目）は勝手に決めない。仮の値で実装するときは定数にして `// TODO(仕様未定)` とコメントし、ユーザーに報告する
- 魔法のダメージ・クールダウン・速度などの数値は、MagicManager のコンストラクタに置く（2026-11-10 に決定。今は仮の値で `// TODO(仕様未定)`）。JSON から読む仕組みは未導入
- 魔法の種類の一覧（enum）は `EnMagicType` の 1 つだけにする。名前は Stone / Fire / Ice / Thunder / Dark / Heal / Ghost / Enemy で統一する（`MagicType.h` に残っている古い enum は使わない）。魔法が入っていない（空欄の）スロットは `None` で表す。`None` は魔法の種類ではないので、種類の数（`Max`）に数えない
- 今のマイルストーンより後の段階の機能（演出など）を、先に作り込まない

## コーディング上の注意

- コーディング規約は [Game05/Docs/CODING_RULE.md](Game05/Docs/CODING_RULE.md)。コードを説明・レビューするときはこれに沿い、合っていない所はルール番号（R-01 など）を添えてヒントとして伝える
- 自作ファイルは UTF-8（BOM付き）・CRLF（`Game05/Game/.editorconfig`）。`main.cpp` も含めて移行済み。BOM なしで保存すると日本語コメントでビルドが壊れることがあるので注意
- コメントは日本語で書く
- アセットのファイル名とフォルダ名に日本語を使わない。テクスチャの解像度は 2 のべき乗にする

## Git の運用

- `main` ブランチに直接コミットする（一人開発のため）
- コミットメッセージは日本語で「〇〇の実装」「〇〇の修正」「〇〇の追加」の形にする
- コミットは頼まれたら行ってよい。`git push` は必ず事前にユーザーに確認する
- `.vs/`・`x64/`・`*.user` などのビルド生成物や個人設定はコミットしない（`.gitignore` 参照）
- `Game05/Docs/` で Git に上げるのは、自分で書いた `GameSpec.md`・`CODING_RULE.md`・`ASSET_LICENSE.md` の3つだけ（`.gitignore` で、この3つ以外を無視している。2026-10-28 から）。それ以外はこのPCにだけ置く。それより前のコミットには残っている
  - 話題の記録（`TOPIC_LOG.md`・`topics/`）：Claude と続きから話すための学習メモ。公開リポジトリの履歴をゲームの変更だけにするため
  - 学校配布の k2Engine の教材（`index.html`・`DebugGui.html`・`EngineChanges.html`・`Textbook/`）：自分のものではなく、公開してよいか確認できていないため
  - `Game05/Docs/` に自分の資料を新しく足して Git に上げたいときは、`.gitignore` の `!` の行に足す
- コミット前に `git status` で、意図しないファイル（エンジン側の変更、一時ファイル）が含まれていないか確認する

## アセット（モデル・テクスチャ・音・フォントなど）とライセンス

- GitHub のリポジトリは**公開（public）**。push したファイルは誰でもダウンロードできるので、再配布禁止の素材を上げると規約違反になる
- アセットの出所とライセンスは [Game05/Docs/ASSET_LICENSE.md](Game05/Docs/ASSET_LICENSE.md) で管理する。ゲームの「クレジット表記」（Notion のタスク）もここから作る
- **アセットをゲームに入れるとき**は、先にライセンスを確認してユーザーに報告する
  - 確認すること：配布元、ライセンスの名前、商用利用（GFF 応募を含む）、改変、クレジット表記の要否と書き方、再配布の可否、AI 生成ならその利用規約
  - ライセンスの本文や配布ページを読んで確認する。分からない・読めないときは「要確認」としてユーザーに伝え、推測で「大丈夫」と言わない
- **Git に上げる前**に、ステージしたファイルにアセットが含まれていないかを見る。含まれていたら、ASSET_LICENSE.md で再配布してよいかを確認する
  - 再配布禁止・未確認のものは、コミットせず `.gitignore` に追加することをユーザーに提案する（入手方法は ASSET_LICENSE.md に書いておく）
  - すでに push 済みの素材が再配布禁止だと分かったら、すぐにユーザーに報告する（履歴から消すかどうかはユーザーが決める）
- アセットのファイル（モデル、テクスチャなど）の作成・移動・フォルダ整理は、学習モードの対象外として Claude が行ってよい。ただし読み込みパスはコードに書かれているので、移動するときはコード側の変更箇所をユーザーに伝える（コードは書き換えない）
- ファイル名・フォルダ名に日本語を使わない

## Notion の運用

- タスク管理は Notion のデータベース「カッパ杯Winter_立花玲穏」（`collection://3f881ee2-7118-8088-aa38-000bdbf4402d`）を使う。スケジュールと優先順位はここが正
  - 名前がよく似た「カッパ杯winter_立花玲穏」（w が小文字）は古いもの。読まない・触らない
- 主なプロパティ：`タスク名`、`ステータス`（未着手 / 進行中 / 完了）、`選択`（マイルストーン：プロトタイプ / α版 / β版 / マスター・提出）、`日付`、`ジャンル`、`要素タイプ`、`親アイテム` / `サブアイテム`
- マイルストーン：プロトタイプ 〜11/1、α版 〜11/16、β版 〜12/16（2026-12-07 にユーザーが訂正）、GFF 応募 12/31（2026年）
- 作業を始める前に、対応する Notion タスクを確認する。何をやるか決まっていなければ、`日付` が近い未着手のタスクを提案する
- **Notion への書き込み（ステータスの変更、タスクの追加、日付の変更）は、毎回ユーザーに確認してから行う**
- 作業中に見つけたバグややり残しは、タスクとして追加するかをユーザーに提案する。勝手に追加しない
- コミットしたら、対応するタスクのステータスを「完了」にするかをユーザーに確認する
