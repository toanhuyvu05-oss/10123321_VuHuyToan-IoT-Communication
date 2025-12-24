import asyncio
from aiocoap import *
from aiocoap.resource import Resource, Site


# ===== Resource chính: nhận dữ liệu từ ESP =====
class EnvResource(Resource):
    async def render_post(self, request):
        payload = request.payload.decode("utf-8")
        print(" Nhận dữ liệu từ ESP:", payload)

       return Message(
            payload=b"OK",
            code=Code.CHANGED
        )


# ===== Resource discovery: /.well-known/core =====
class DiscoveryResource(Resource):
    async def render_get(self, request):
        payload = b'</sensor/env>;rt="environment";if="sensor"'
        return Message(payload=payload)


async def main():
    root = Site()

    # Resource chính
    root.add_resource(['sensor', 'env'], EnvResource())

    # Resource discovery (BẮT BUỘC nếu muốn dùng aiocoap-client)
    root.add_resource(['.well-known', 'core'], DiscoveryResource())

    await Context.create_server_context(
        root,
        bind=('192.168.1.209', 5683)  # ⚠️ IP PC chạy server
    )

    print(" CoAP Server đang chạy:")
    print(" → coap://192.168.1.209:5683/sensor/env")
    print(" → coap://192.168.1.209:5683/.well-known/core")

    await asyncio.get_running_loop().create_future()


if __name__ == "__main__":
    asyncio.run(main())
