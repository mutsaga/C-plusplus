# NPC Client

간단한 개요

`NPC Client` 프로젝트는 클라이언트 측 애플리케이션으로, `NPC Server`와 통신하여 서비스(게임/시뮬레이션 등)를 수행합니다. 이 문서는 빌드 및 실행 방법, 요구사항, 자주 발생하는 문제와 해결 방법을 간략히 정리합니다.

## 전제 조건
- 운영체제: Windows
- 개발 도구: Microsoft Visual Studio 2022 이상
- C++ 툴체인(예: MSVC v143) 설치
- 필요한 선택적 컴포넌트:
  - MFC 및 ATL 지원(프로젝트가 MFC를 사용하면 필수)
  - Windows SDK (프로젝트에서 요구하는 버전)

## 설치(Visual Studio)
1. `Visual Studio Installer` 실행
2. `Modify` 클릭
3. `Individual components` 탭에서 아래 항목을 확인/설치:
   - `MSVC v143 - VS 2022 C++ x64/x86 build tools` (또는 사용중인 툴셋)
   - `MFC and ATL support` (프로젝트가 MFC를 사용하면 체크)
   - `Windows 10/11 SDK` (프로젝트 요구 버전)
4. 설치 완료 후 Visual Studio 재시작

## 빌드 방법
1. Visual Studio에서 솔루션(.sln) 파일을 연다.
2. `Configuration`(Debug/Release)과 `Platform`(Win32/x64)을 선택한다.
3. 솔루션 또는 `NPC Client` 프로젝트를 오른쪽 클릭하여 `Rebuild` 또는 `Build` 실행.

명령행(예시):
```
msbuild "<Solution>.sln" /p:Configuration=Release /p:Platform=x64
```

## 실행
- 빌드 후 생성된 실행파일은 `$(OutDir)` 폴더(대개 `Debug` 또는 `Release`)에 위치합니다.
- 서버와 통신해야 정상 동작하므로 `NPC Server`가 실행 중인지 확인하세요.

## 자주 발생하는 문제
- 오류: `MSB8041` - "MFC libraries are required for this project." 
  - 해결: Visual Studio Installer -> Modify -> `MFC and ATL support` 설치하거나, 프로젝트 속성(`Configuration Properties -> General -> Use of MFC`)에서 MFC 사용을 `Use Standard Windows Libraries`로 변경.

- 빌드 툴셋/SDK 불일치
  - 해결: `Project Properties -> General -> Platform Toolset`를 설치된 툴셋으로 변경하거나, 해당 툴셋을 설치.

## 코드 스타일 및 기여 가이드
- 간단히: 기존 코드 스타일을 따르며, 변경 시 적절한 주석과 문서화를 추가하십시오.
- PR 전에 빌드 및 기본 동작(간단한 실행 경로) 확인 권장.

## 참고 파일
- 프로젝트 파일: `NPC Client.vcxproj`
- 필터(파일 그룹): `NPC Client.vcxproj.filters`

문제가 지속되면 에러 로그와 사용 중인 Visual Studio 구성(버전, 툴셋, 설치된 컴포넌트)을 제공해 주십시오.
