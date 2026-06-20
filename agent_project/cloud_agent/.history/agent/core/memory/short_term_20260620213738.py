"""由Redis 支持的短期对话内存
消息按 用户/会话存储，并基于TTL 过期
当消息数量超过COMPRESSION_THRESHOLD时，较旧的消息会自动被修剪，仅保留最近的消息
"""
