
## Exercise 2.2 — Todo Backend

- GET /todos：取得所有 Todo。
- POST /todos：新增 Todo。
- 使用 std::vector 儲存資料。
- 使用 std::mutex 保護共享資料。
- 支援輸入驗證與 HTTP Status Code。
- 使用 Multi-stage Docker Build。
- 使用 Kubernetes Deployment 和 ClusterIP Service。

Docker Image: zhoulei40/todo-backend:2.2

## Exercise 2.4 — The project, step 9

- 將 Deployment 和 Service 移至 project Namespace。
- 保留原本的 HTTP API 與 Docker Image。
- 維持 Todo App 與 Backend 的內部 HTTP 通訊。

## Exercise 2.8

- Deploy PostgreSQL as a StatefulSet with one replica.
- Use a Headless Service and persistent storage.
- Configure database access using ConfigMap and Secret.
- Store todos in PostgreSQL using libpq.
- Use parameterized SQL queries and RAII.

## Exercise 2.9

- Create a CronJob that runs every hour.
- Retrieve a random Wikipedia article using HTTP redirect.
- Create a new todo through the backend API.
- Store the generated todo in PostgreSQL.
