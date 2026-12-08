#include"D3D.hyd"
#include<stdio.h>
#include"../../src/core.hyd"
#include"../Window/window.hyd"
#include <Unknwn.h>
#include<assert.h>
IDXGIAdapter1* D3D::adapter = nullptr;
ID3D12Device* D3D::device = nullptr;
ID3D12CommandQueue* D3D::commandQueue = nullptr;
bool D3D::Init() {
	IDXGIFactory6* factory=nullptr;
    HRESULT hr = CreateDXGIFactory2(
        0,
        __uuidof(IDXGIFactory6),
        reinterpret_cast<void**>(&factory)
    );
    

    assert(SUCCEEDED(hr), "Failed to query IDXGISwapChain interface");

        for (UINT i = 0; ; ++i)
        {
            IDXGIAdapter1* adaptertemp = nullptr;

            HRESULT hr = factory->EnumAdapters1(i, &adaptertemp);

            if (hr == DXGI_ERROR_NOT_FOUND)
                break;

            if (FAILED(hr))
                break;

         
            DXGI_ADAPTER_DESC1 desc = {};

            hr = adaptertemp->GetDesc1(&desc);
            if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
            {
                adaptertemp->Release();
                continue;
            }

            adapter = adaptertemp;
            adaptertemp=nullptr;
        }
        
        DXGI_ADAPTER_DESC1 desc = {};

        hr = adapter->GetDesc1(&desc);
        //printf("Using adapter: %ls\n", desc.Description);

        ID3D12Debug* debug = nullptr;

        hr = D3D12GetDebugInterface(
            IID_PPV_ARGS(&debug)
        );

        if (SUCCEEDED(hr))
        {
            debug->EnableDebugLayer();

            debug->Release();
            debug = nullptr;
        }
        hr = D3D12CreateDevice(
            adapter,
            D3D_FEATURE_LEVEL_11_0,
            IID_PPV_ARGS(&device)
        );
        assert(SUCCEEDED(hr), "Failed to query IDXGISwapChain interface");

      D3D12_COMMAND_QUEUE_DESC desc1 = {};

        desc1.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
        desc1.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;
        desc1.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
        desc1.NodeMask = 0;

        hr = device->CreateCommandQueue(
            &desc1,
            IID_PPV_ARGS(&commandQueue)
        );
        commandQueue->SetName(L"HYDGame Direct Queue");
        assert(SUCCEEDED(hr), "Failed to query IDXGISwapChain interface");

		hr=factory->CreateSwapChain(
			commandQueue,
			nullptr,
			reinterpret_cast<IDXGISwapChain**>(&swapChain)
		);
        assert(SUCCEEDED(hr), "Failed to query IDXGISwapChain interface");

        DXGI_SWAP_CHAIN_DESC1 desc2{};
		desc2.Width = window::width;
        desc2.Height = window::height;
        desc2.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        IDXGISwapChain1*temp1=nullptr;
        hr=factory->CreateSwapChainForHwnd(
            commandQueue,
			window::instance->GetNativewindow(),
            &desc2,
            nullptr,
            nullptr,
            &temp1);
        assert(SUCCEEDED(hr), "Failed to query IDXGISwapChain interface");
        factory->Release();
		factory = nullptr;
        hr = temp1->QueryInterface(
            IID_PPV_ARGS(&swapChain)
        );
        assert(SUCCEEDED(hr),"Failed to query IDXGISwapChain interface");

        D3D12_DESCRIPTOR_HEAP_DESC desc3{};
		desc3.NumDescriptors = 2;
		desc3.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
		desc3.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
		hr = device->CreateDescriptorHeap(
			&desc3,
			IID_PPV_ARGS(&rtvHeap)
		);
		assert(SUCCEEDED(hr), "Failed to query IDXGISwapChain interface");
		descriptorSize = device->GetDescriptorHandleIncrementSize(
			D3D12_DESCRIPTOR_HEAP_TYPE_RTV
		);
        D3D12_CPU_DESCRIPTOR_HANDLE handle =
            rtvHeap->GetCPUDescriptorHandleForHeapStart();

		swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffers[0]));
		swapChain->GetBuffer(1, IID_PPV_ARGS(&backBuffers[1]));

        for(auto a: backBuffers) {
			device->CreateRenderTargetView(
				a,
				nullptr,
				handle
			);
			handle.ptr += descriptorSize;
		}
        hr = device->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_DIRECT,
            IID_PPV_ARGS(&commandContext->commandAllocator)
        );
        assert(SUCCEEDED(hr), "Failed to query IDXGISwapChain interface");
		hr = device->CreateCommandList(
			0,
			D3D12_COMMAND_LIST_TYPE_DIRECT,
			commandContext->commandAllocator,
			nullptr,
			IID_PPV_ARGS(&commandContext->commandList)
		);
        assert(SUCCEEDED(hr), "Failed to query IDXGISwapChain interface");

        hr = device->CreateFence(
            0,
            D3D12_FENCE_FLAG_NONE,
            IID_PPV_ARGS(&fence)
        );
		assert(SUCCEEDED(hr), "Failed to query IDXGISwapChain interface");

        fenceEvent = CreateEvent(
            nullptr,
            FALSE,
            FALSE,
            nullptr
        );

        commandQueue->Signal(fence, ++fenceValue);

        if (fence->GetCompletedValue() < fenceValue)
        {
            fence->SetEventOnCompletion(
                fenceValue,
                fenceEvent
            );

            WaitForSingleObject(fenceEvent, INFINITE);
        }
    return true;
}


void D3D::BeginFrament() {
	commandContext->commandAllocator->Reset();
	commandContext->commandList->Reset(commandContext->commandAllocator, nullptr);
	D3D12_CPU_DESCRIPTOR_HANDLE handle =
		rtvHeap->GetCPUDescriptorHandleForHeapStart();
	handle.ptr += descriptorSize * swapChain->GetCurrentBackBufferIndex();
	commandContext->commandList->OMSetRenderTargets(
		1,
		&handle,
		FALSE,
		nullptr
	);
}

void D3D::EndFrament() {
	commandContext->commandList->Close();
	ID3D12CommandList* commandLists[] = { commandContext->commandList };
	commandQueue->ExecuteCommandLists(
		1,
		commandLists
	);
	swapChain->Present(1, 0);
	commandQueue->Signal(fence, ++fenceValue);
	if (fence->GetCompletedValue() < fenceValue)
	{
		fence->SetEventOnCompletion(
			fenceValue,
			fenceEvent
		);
		WaitForSingleObject(fenceEvent, INFINITE);
	}
}

void D3D::Shutdown() {
	if (device) {
		device->Release();
		device = nullptr;
	}
	if (adapter) {
		adapter->Release();
		adapter = nullptr;
	}
}