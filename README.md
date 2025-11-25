# DirectX11 Game Engine

DirectX11을 기반으로 한 간단한 게임 엔진입니다. Unity처럼 Assimp를 사용하여 3D 모델을 로드하고 게임을 만들 수 있습니다.

## 프로젝트 구조

```
DirectX11/
├── Engine/
│   ├── Core/           # 핵심 엔진 시스템
│   │   ├── Window.h/cpp      # 윈도우 관리
│   │   ├── Renderer.h/cpp    # DirectX11 렌더러
│   │   ├── Input.h/cpp       # 입력 시스템
│   │   ├── Game.h/cpp        # 게임 루프 베이스 클래스
│   │   ├── Camera.h/cpp      # 카메라 시스템
│   │   ├── ResourceManager.h/cpp  # 리소스 관리
│   │   ├── GameObject.h/cpp  # 게임 오브젝트
│   │   └── Scene.h/cpp        # 씬 관리
│   ├── Graphics/       # 그래픽스 시스템
│   │   ├── Shader.h/cpp      # 셰이더 관리
│   │   ├── Mesh.h/cpp        # 메시 렌더링
│   │   ├── Model.h/cpp       # Assimp 모델 로더
│   │   ├── Texture.h/cpp     # 텍스처 로더
│   │   └── ConstantBuffer.h/cpp  # 상수 버퍼
│   └── Shaders/        # HLSL 셰이더 파일
│       ├── BasicVertexShader.hlsl
│       └── BasicPixelShader.hlsl
├── Examples/           # 예제 게임
│   └── ExampleGame.h/cpp
├── Assets/             # 게임 애셋 (모델, 텍스처 등)
├── main.cpp           # 엔트리 포인트
└── CMakeLists.txt     # CMake 빌드 설정
```

## 주요 기능

- **윈도우 관리**: Windows API를 사용한 윈도우 생성 및 메시지 처리
- **DirectX11 렌더링**: 완전한 DirectX11 렌더링 파이프라인
- **입력 시스템**: 키보드 및 마우스 입력 처리
- **Assimp 모델 로딩**: OBJ, FBX, DAE 등 다양한 3D 모델 형식 지원
- **텍스처 시스템**: 텍스처 로딩 및 바인딩
- **카메라 시스템**: 자유로운 카메라 이동 및 회전
- **씬 시스템**: 게임 오브젝트 관리
- **리소스 매니저**: 모델 및 텍스처 캐싱
- **셰이더 시스템**: HLSL 셰이더 로드 및 컴파일

## 빌드 방법

### 요구사항
- Windows 10 이상
- Visual Studio 2019 이상 (또는 다른 C++17 지원 컴파일러)
- CMake 3.15 이상
- Windows SDK (DirectX11 포함)
- **Assimp 라이브러리** (모델 로딩용)

### Assimp 설치

#### 방법 1: vcpkg 사용 (권장)
```bash
vcpkg install assimp:x64-windows
```

CMake에서 vcpkg를 사용하려면:
```bash
cmake .. -DCMAKE_TOOLCHAIN_FILE=[vcpkg root]/scripts/buildsystems/vcpkg.cmake
```

#### 방법 2: 수동 설치
1. [Assimp GitHub](https://github.com/assimp/assimp)에서 소스 다운로드
2. CMake로 빌드
3. CMakeLists.txt에서 `ASSIMP_ROOT_DIR` 변수 설정

### 빌드 단계

1. **CMake 빌드 디렉토리 생성**
```bash
mkdir build
cd build
```

2. **CMake 설정**
```bash
cmake .. -DCMAKE_TOOLCHAIN_FILE=[vcpkg root]/scripts/buildsystems/vcpkg.cmake
```

또는 Assimp를 수동으로 설치한 경우:
```bash
cmake .. -DASSIMP_ROOT_DIR=C:/path/to/assimp
```

3. **프로젝트 빌드**
```bash
cmake --build . --config Release
```

## 사용 방법

### 모델 로드하기

```cpp
#include "Engine/Core/ResourceManager.h"
#include "Engine/Core/GameObject.h"
#include "Engine/Core/Scene.h"

// 리소스 매니저를 통해 모델 로드
auto& resourceManager = ResourceManager::GetInstance();
auto model = resourceManager.LoadModel(device, "Assets/models/cube.obj");

if (model) {
    // 게임 오브젝트 생성
    auto gameObject = std::make_shared<GameObject>("Cube");
    gameObject->SetModel(model);
    gameObject->SetPosition(0.0f, 0.0f, 0.0f);
    gameObject->SetRotation(0.0f, 45.0f, 0.0f);
    gameObject->SetScale(1.0f, 1.0f, 1.0f);
    
    // 씬에 추가
    scene->AddGameObject(gameObject);
}
```

### 카메라 사용하기

```cpp
#include "Engine/Core/Camera.h"

auto camera = std::make_shared<Camera>();
camera->SetPosition(0.0f, 0.0f, -5.0f);
camera->SetProjection(XM_PI / 4.0f, aspectRatio, 0.1f, 100.0f);

// 카메라 이동
camera->MoveForward(1.0f);
camera->MoveRight(1.0f);
camera->Rotate(0.1f, 0.1f, 0.0f);
```

### 씬 렌더링

```cpp
void Render() {
    shader->SetShader(context);
    
    MatrixBuffer matrices;
    for (auto& gameObject : scene->GetGameObjects()) {
        matrices.world = XMMatrixTranspose(gameObject->GetWorldMatrix());
        matrices.view = XMMatrixTranspose(camera->GetViewMatrix());
        matrices.projection = XMMatrixTranspose(camera->GetProjectionMatrix());
        
        matrixBuffer->Update(context, &matrices);
        matrixBuffer->SetVSBuffer(context, 0);
        
        gameObject->Render(context);
    }
}
```

### 입력 처리

```cpp
void Update(float deltaTime) {
    Input* input = &Input::GetInstance();
    
    if (input->IsKeyDown('W')) {
        camera->MoveForward(speed * deltaTime);
    }
    if (input->IsKeyDown('S')) {
        camera->MoveForward(-speed * deltaTime);
    }
    // ...
}
```

## 지원하는 모델 형식

Assimp를 통해 다음 형식을 지원합니다:
- OBJ
- FBX
- DAE (Collada)
- 3DS
- X
- 그리고 Assimp가 지원하는 기타 형식들

## 확장 가능성

이 엔진은 기본적인 구조를 제공하며, 다음과 같은 기능을 추가할 수 있습니다:

- 물리 엔진 통합 (Bullet, PhysX 등)
- 사운드 시스템
- 애니메이션 시스템
- 더 고급 조명 (PBR 등)
- 포스트 프로세싱
- GUI 시스템
- 네트워킹

## 라이선스

이 프로젝트는 교육 목적으로 제작되었습니다.
