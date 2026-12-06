# TODO app
用C++17和cpp-httplib 實作的 HTTP Server，
透過 Docker 打包並部署至 Kubernetes。
預設監聽 Port 8080，可透過 PORT 環境變數修改。
## Build locally

```bash
cmake -S . -B build
cmake --build build
```

## Run locally
```bash
PORT=3000 ./build/todo-app
```
## Build Docker Image
```bash
docker build -t todo-app:1.2 .
```
## Run Container
```bash
docker run --rm -e PORT=3000 todo-app:1.2
```
## Deploy to Kubernetes
```bash
kubectl create deployment todo-app --image=zhoulei40/todo-app:1.2
```
## Configure PORT
```bash
kubectl set env deployment/todo-app PORT=3000
kubectl rollout status deployment/todo-app
```
## View Logs

```bash
kubectl logs deployment/todo-app
```

預期輸出：

```text
Server started in port 3000
```