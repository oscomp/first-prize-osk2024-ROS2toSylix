1. 题目信息如下：  
    | 题目ID | 题目内容|  
    | ---- | ---- |  
    | proj91 | 移植ROS2到SylixOS |  
2. 详细说明文档，见./docs文件夹下，或点击[链接](./docs/ROS2移植到SylixOS项目文档.pdf)
3. 例子所在位置
    - examples文件夹(包含源代码和可执行文件):
        - 进程间通信：minimal_pub,minimal_pub
        - 进程内单执行器:intra_single
        - 进程内多执行器:intra_multi
        - 话题发布:借助“Topics”的Publish/Subscribe
    - intra_process_com文件夹(包含可执行文件):
        - 描述：进程内通信
        - 可执行文件：intra_process_com
    - QoS_examples文件夹(包含可执行文件):
        - 描述：服务质量
        - 可执行文件：listener、talker
    - lifecycle文件夹(包含可执行文件):
        - 描述：支持具有托管生命周期的节点
        - 可执行文件:
            - lifecycle_listener
            - lifecycle_talker
            - lifecycle_service_client
    - pingpong文件夹(包含可执行文件):
        - 描述：同一进程中的多个执行器（在回调组级别）
        - 可执行文件：pingpong
