# Log Output

## Exercise 1.10 — Even more services

同一個 Pod 包含兩個 Container，透過 emptyDir Volume 共享檔案。

- log-writer：啟動時產生 UUID，每隔 5 秒將 Timestamp 與 UUID 追加至檔案。
- log-reader：讀取共享檔案，透過 Port 3000 提供 HTTP GET Endpoint。
- 共享檔案：/app/files/output.log
- 兩個 Container 使用同一個 Image，分別執行 writer.py 與 reader.py。

## Build and push

在 Repository 根目錄執行：

    docker build -t zhoulei40/log-output:1.10 ./log_output
    docker push zhoulei40/log-output:1.10

## Deploy

    kubectl apply -f ping_pong/manifests/
    kubectl apply -f log_output/manifests/
    kubectl rollout status deployment/log-output
    kubectl get pods -l app=log-output

預期 Log Output Pod 顯示 2/2 Running。

## View logs

    kubectl logs deployment/log-output -c log-writer --tail=5
    kubectl logs deployment/log-output -c log-reader --tail=5

## Verify shared file

    kubectl exec deployment/log-output -c log-reader -- cat /app/files/output.log

## HTTP access

需事先設定 k3d 的 8081:80 Port Mapping，並避免其他 Ingress
使用相同 Host 與根路徑。若先前部署過官方圖片範例，可移除其 Ingress：

    kubectl delete ingress dwk-material-ingress --ignore-not-found

Log Output 與 Ping-pong 共用 log-output-ingress：

- / → log-output-svc:2345
- /pingpong → ping-pong-svc:2345

驗證：

    curl -i http://localhost:8081/
    curl http://localhost:8081/pingpong

Log Output 應回傳 HTTP 200 與累積的 Log 內容。
writer 每隔約 5 秒新增一行，同一次執行期間的 UUID 保持相同。

## Storage lifecycle

emptyDir 在同一個 Pod 內的 Container 重新啟動後仍會保留資料；
Pod 被刪除並替換後，舊資料會消失。
writer 程式重新啟動時會產生新的 UUID。

## Exercise 2.1 — Connecting pods

- 使用 urllib.request 發送 HTTP GET。
- 透過 Kubernetes Service DNS 存取 Ping-pong。
- 移除共享 Counter Volume。
- 保留 Writer 與 Reader 的 emptyDir。
- 新增 HTTP Timeout 與錯誤處理。

Reader Image: zhoulei40/log-output:2.1

## Exercise 2.3 — Keep them separated

- 將 Deployment 和 Service 移至 exercises Namespace。
- 透過 Service Name 與 Ping-pong 通訊。
- 使用 kubens 管理預設 Namespace。

## Exercise 2.5 - Documentation and ConfigMaps

- Created a ConfigMap for Log Output.
- Mounted information.txt as a ConfigMap volume.
- Injected MESSAGE using configMapKeyRef.
- Updated reader.py to display both configuration values.
- Reader image: zhoulei40/log-output:2.5.2
