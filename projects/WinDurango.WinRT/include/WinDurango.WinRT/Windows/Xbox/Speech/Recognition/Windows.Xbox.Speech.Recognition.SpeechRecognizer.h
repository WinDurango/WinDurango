#pragma once
#include "Windows.Xbox.Speech.Recognition.SpeechRecognizer.g.h"

namespace winrt::Windows::Xbox::Speech::Recognition::implementation
{
    struct SpeechRecognizer : SpeechRecognizerT<SpeechRecognizer>
    {
        SpeechRecognizer() = default;

        void Close();
        winrt::Windows::Foundation::IAsyncOperation<winrt::Windows::Xbox::Speech::Recognition::SpeechRecognitionResult> RecognizeAsync();
        winrt::Windows::Foundation::IAsyncAction PreloadGrammarsAsync();
        winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizerSettings Settings();
        winrt::Windows::Xbox::Speech::Recognition::SpeechGrammarSet Grammars();
        void StartContinuousRecognition();
        void StopContinuousRecognition();
        void ResumeContinuousRecognition();
        bool PauseOnContinuousRecognitionResultAvailable();
        void PauseOnContinuousRecognitionResultAvailable(bool value);
        winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizerInformation GetRecognizer();
        void SetRecognizer(winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizerInformation const& recognizerInformation);
        winrt::event_token AudioProblemOccurred(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizer, winrt::Windows::Xbox::Speech::Recognition::SpeechAudioProblemOccurredEventArgs> const& handler);
        void AudioProblemOccurred(winrt::event_token const& token) noexcept;
        winrt::event_token AudioCaptureStateChanged(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizer, winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizerAudioCaptureStateChangedEventArgs> const& handler);
        void AudioCaptureStateChanged(winrt::event_token const& token) noexcept;
        winrt::event_token ContinuousRecognitionResultAvailable(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizer, winrt::Windows::Xbox::Speech::Recognition::ContinuousSpeechRecognitionResultEventArgs> const& handler);
        void ContinuousRecognitionResultAvailable(winrt::event_token const& token) noexcept;
        winrt::event_token ContinuousRecognitionStatusChanged(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizer, winrt::Windows::Xbox::Speech::Recognition::ContinuousSpeechRecognitionStatusEventArgs> const& handler);
        void ContinuousRecognitionStatusChanged(winrt::event_token const& token) noexcept;
        winrt::event_token HypothesisAvailable(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizer, winrt::Windows::Xbox::Speech::Recognition::SpeechHypothesisResultEventArgs> const& handler);
        void HypothesisAvailable(winrt::event_token const& token) noexcept;
        winrt::event_token SoundStarted(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizer, winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizerSoundStartedEventArgs> const& handler);
        void SoundStarted(winrt::event_token const& token) noexcept;
        winrt::event_token SoundEnded(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizer, winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizerSoundEndedEventArgs> const& handler);
        void SoundEnded(winrt::event_token const& token) noexcept;
        winrt::event_token PhraseStarted(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizer, winrt::Windows::Xbox::Speech::Recognition::SpeechRecognizerPhraseStartedEventArgs> const& handler);
        void PhraseStarted(winrt::event_token const& token) noexcept;

    private:
        bool m_PauseOnContinuousRecognitionResultAvailable = false;
    };
}
namespace winrt::Windows::Xbox::Speech::Recognition::factory_implementation
{
    struct SpeechRecognizer : SpeechRecognizerT<SpeechRecognizer, implementation::SpeechRecognizer>
    {
    };
}
