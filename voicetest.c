#include <stdio.h>
#include <windows.h>
#include <sapi.h>
// Function to initialize SAPI and speak a text
void speakText(const wchar_t *text) {
    ISpVoice *pVoice = NULL;

    // Initialize COM library
    if (FAILED(CoInitialize(NULL))) {
        printf("Failed to initialize COM library.\n");
        return;
    }

    // Create SAPI voice instance
    HRESULT hr = CoCreateInstance(
        &CLSID_SpVoice,  // Class ID of SAPI voice
        NULL,            // No aggregation
        CLSCTX_ALL,      // Use all contexts
        &IID_ISpVoice,   // Interface ID for voice
        (void **)&pVoice // Pointer to store the created voice object
    );

    if (SUCCEEDED(hr)) {
        // Speak the given text
        pVoice->lpVtbl->Speak(pVoice, text, 0, NULL);
        // Release the voice object
        pVoice->lpVtbl->Release(pVoice);
        pVoice = NULL;
    }

    // Uninitialize COM
    CoUninitialize();
}

int main() {
    speakText(L"Hello! This is a voice test.");
    return 0;
}
