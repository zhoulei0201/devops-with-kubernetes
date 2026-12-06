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
docker build -t todo-app:1.2 .
```

## Run Container（執行容器）

```bash
docker run --rm -e PORT=3000 todo-app:1.2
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