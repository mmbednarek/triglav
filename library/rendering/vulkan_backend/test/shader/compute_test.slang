RWStructuredBuffer<uint> buffer;

[numthreads(16, 1, 1)]
void cs_main(uint32_t threadID : SV_DispatchThreadID)
{
    buffer[threadID] = 2 * threadID + 1;
}