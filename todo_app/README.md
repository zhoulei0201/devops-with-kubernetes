# Todo App

使用 C++17 和 cpp-httplib 實作的 HTTP Server，
透過 Docker 打包並使用 Kubernetes 進行宣告式部署。

預設監聽 Port 8080，可透過 PORT 環境變數修改。

## Build locally（本機編譯）

```bash
cmake -S . -B build
cmake --build build
```

## Run locally（本機執行）

```bash
PORT=3000 ./build/todo-app
```

## Build Docker Image（建立映像檔）

```bash
docker build -t todo-app:1.5 .
```

## Run Container（執行容器）

```bash
docker run --rm -e PORT=3000 todo-app:1.5
```

## Deploy to Kubernetes（宣告式部署）

```bash
kubectl apply -f manifests/deployment.yaml
```

## Configure PORT（設定環境變數）

修改 manifests/deployment.yaml 中的 PORT：

```yaml
env:
  - name: PORT
    value: "3000"
```

重新套用設定：

```bash
kubectl apply -f manifests/deployment.yaml
```

## View Logs（查看日誌）

```bash
kubectl logs deployment/todo-app
```

## Delete Deployment（移除部署）

```bash
kubectl delete -f manifests/deployment.yaml
```
## HTTP Endpoint

目前支援 GET /，回傳簡單的 HTML 網頁。

## Port Forwarding（連接埠轉發）

部署應用程式：

```bash
kubectl apply -f manifests/deployment.yaml
```

將本機 Port 3004 轉發至 Pod 的 Port 3000：

```bash
kubectl port-forward deployment/todo-app 3004:3000
```

使用瀏覽器開啟：

http://localhost:3004

預期顯示 Todo App 網頁。
## NodePort Service（Exercise 1.6 舊版）

部署應用程式：

    kubectl apply -f manifests/

瀏覽器開啟：http://localhost:8082

- Host Port: 8082
- NodePort: 30080
- Service Port: 1234
- Target Port: 3000

需事先設定 k3d 的 8082:30080 Port Mapping。

## Ingress Access

目前版本使用 ClusterIP Service 與 Ingress，
取代原本的 NodePort Service。

部署應用程式：

    kubectl apply -f manifests/

瀏覽器開啟：http://localhost:8081

網路架構：

- Host Port: 8081
- Ingress Controller: Traefik
- Ingress Path: /
- Service Type: ClusterIP
- Service Port: 1234
- Target Port: 3000

需事先設定 k3d 的 8081:80 Port Mapping，
並確保沒有其他 Ingress 使用相同的根路徑。

## Persistent Image Cache

- 使用 curl 從 Lorem Picsum 下載圖片。
- 使用 filesystem 檢查圖片的修改時間。
- Cache TTL 為 10 分鐘。
- 使用 Mutex 避免多個 Thread 同時更新圖片。
- 使用暫存檔及 rename 安全替換圖片。
- 使用 Persistent Volume 保留圖片快取。

Docker Image: zhoulei40/todo-app:1.12.1

部署方式（Repository 根目錄）：

    docker exec k3d-k3s-default-agent-0 mkdir -p /tmp/todo
    kubectl apply -f storage/todo-pv.yaml
    kubectl apply -f storage/todo-pvc.yaml
    kubectl delete ingress log-output-ingress --ignore-not-found
    kubectl apply -f todo_app/manifests/

瀏覽器開啟：http://localhost:8081/


## Todo UI

- 新增文字輸入框，限制最多 140 個字元。
- 新增 Send Button，目前尚未實作送出功能。
- 顯示三筆 Hardcoded Todos。
- 保留 Persistent Volume 圖片快取功能。

Docker Image: zhoulei40/todo-app:1.13

瀏覽器開啟：http://localhost:8081/

## Exercise 2.2 — The project, step 8

- 使用 cpp-httplib Client 與 Todo Backend 通訊。
- 使用 Server-side Rendering 動態產生 Todo List。
- 支援 HTML Form 提交資料。
- 使用 Post/Redirect/Get 設計模式。
- 保留 Persistent Volume 圖片快取功能。

Docker Image: zhoulei40/todo-app:2.2

## Exercise 2.4 — The project, step 9

- 建立 project Namespace。
- 將 Deployment、Service、Ingress 移至 project。
- 解除原本 PV 與 PVC 的綁定。
- 使用 Retain 保留原本的儲存資料。
- 透過 volumeName 將新 PVC 綁定至原本的 PV。
- 驗證圖片快取與 Todo 功能正常運作。

## Exercise 2.6 - The project, step 10

- Removed hard-coded application configurations.
- Created ConfigMaps for Todo App and Todo Backend.
- Injected environment variables using envFrom.
- Updated C++ applications to read configurations at runtime.
- Verified configuration changes without rebuilding images.
- Frontend image: zhoulei40/todo-app:2.6
- Backend image: zhoulei40/todo-backend:2.6
