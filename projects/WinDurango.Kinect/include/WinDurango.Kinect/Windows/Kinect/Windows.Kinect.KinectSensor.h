#pragma once
#pragma comment(lib, "kinect20.lib")
#include <kinect.h>
#include <winrt/Windows.Storage.Streams.h>

#include "Windows.Kinect.AudioBeam.g.h"
#include "Windows.Kinect.AudioBeamFrame.g.h"
#include "Windows.Kinect.AudioBeamFrameArrivedEventArgs.g.h"
#include "Windows.Kinect.AudioBeamFrameReader.g.h"
#include "Windows.Kinect.AudioBeamFrameReference.g.h"
#include "Windows.Kinect.AudioBeamSubFrame.g.h"
#include "Windows.Kinect.AudioBodyCorrelation.g.h"
#include "Windows.Kinect.AudioSource.g.h"
#include "Windows.Kinect.ColorCameraSettings.g.h"
#include "Windows.Kinect.ColorFrame.g.h"
#include "Windows.Kinect.ColorFrameArrivedEventArgs.g.h"
#include "Windows.Kinect.ColorFrameReader.g.h"
#include "Windows.Kinect.ColorFrameReference.g.h"
#include "Windows.Kinect.ColorFrameSource.g.h"
#include "Windows.Kinect.DepthFrame.g.h"
#include "Windows.Kinect.DepthFrameArrivedEventArgs.g.h"
#include "Windows.Kinect.DepthFrameReader.g.h"
#include "Windows.Kinect.DepthFrameReference.g.h"
#include "Windows.Kinect.DepthFrameSource.g.h"
#include "Windows.Kinect.InfraredFrame.g.h"
#include "Windows.Kinect.InfraredFrameArrivedEventArgs.g.h"
#include "Windows.Kinect.InfraredFrameReader.g.h"
#include "Windows.Kinect.InfraredFrameReference.g.h"
#include "Windows.Kinect.InfraredFrameSource.g.h"
#include "Windows.Kinect.LongExposureInfraredFrame.g.h"
#include "Windows.Kinect.LongExposureInfraredFrameArrivedEventArgs.g.h"
#include "Windows.Kinect.LongExposureInfraredFrameReader.g.h"
#include "Windows.Kinect.LongExposureInfraredFrameReference.g.h"
#include "Windows.Kinect.LongExposureInfraredFrameSource.g.h"
#include "Windows.Kinect.MultiSourceFrame.g.h"
#include "Windows.Kinect.MultiSourceFrameArrivedEventArgs.g.h"
#include "Windows.Kinect.MultiSourceFrameReader.g.h"
#include "Windows.Kinect.MultiSourceFrameReference.g.h"
#include "Windows.Kinect.CoordinateMapper.g.h"
#include "Windows.Kinect.CoordinateMappingChangedEventArgs.g.h"
#include "Windows.Kinect.FrameDescription.g.h"
#include "Windows.Kinect.FrameCapturedEventArgs.g.h"
#include "Windows.Kinect.IsAvailableChangedEventArgs.g.h"
#include "Windows.Kinect.KinectSensor.g.h"

namespace winrt::Windows::Kinect::implementation
{
    struct AudioBeam : AudioBeamT<AudioBeam>
    {
        AudioBeam() = default;

        winrt::Windows::Kinect::AudioSource AudioSource();
        winrt::Windows::Kinect::AudioBeamMode AudioBeamMode();
        void AudioBeamMode(winrt::Windows::Kinect::AudioBeamMode const& value);
        float BeamAngle();
        void BeamAngle(float value);
        float BeamAngleConfidence();
        winrt::Windows::Storage::Streams::IInputStream OpenInputStream();
        winrt::Windows::Foundation::TimeSpan RelativeTime();

    private:
        winrt::Windows::Kinect::AudioSource m_audioSource;
		winrt::Windows::Kinect::AudioBeamMode m_audioBeamMode;

        float m_beamAngle = 0.0f;
        float m_beamAngleConfidence = 0.0f;
        winrt::Windows::Storage::Streams::IInputStream m_inputStream;
        Foundation::TimeSpan m_relativeTime;
    };

    struct AudioBeamFrame : AudioBeamFrameT<AudioBeamFrame>
    {
        AudioBeamFrame() = default;

        winrt::Windows::Kinect::AudioSource AudioSource();
        winrt::Windows::Foundation::TimeSpan Duration();
        winrt::Windows::Kinect::AudioBeam AudioBeam();
        winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Kinect::AudioBeamSubFrame> SubFrames();
        winrt::Windows::Foundation::TimeSpan RelativeTimeStart();

    private:
        winrt::Windows::Kinect::AudioSource m_audioSource;
		winrt::Windows::Foundation::TimeSpan m_duration;
        winrt::Windows::Kinect::AudioBeam m_audioBeam;
        winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Kinect::AudioBeamSubFrame> m_subFrames;
        winrt::Windows::Foundation::TimeSpan m_relativeTimeStart;
    };

    struct AudioBeamFrameArrivedEventArgs : AudioBeamFrameArrivedEventArgsT<AudioBeamFrameArrivedEventArgs>
    {
        AudioBeamFrameArrivedEventArgs() = default;

        winrt::Windows::Kinect::AudioBeamFrameReference FrameReference();

    private:
        winrt::Windows::Kinect::AudioBeamFrameReference m_frameReference;
    };

    struct AudioBeamFrameReader : AudioBeamFrameReaderT<AudioBeamFrameReader>
    {
        AudioBeamFrameReader() = default;

        winrt::event_token FrameArrived(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::AudioBeamFrameReader, winrt::Windows::Kinect::AudioBeamFrameArrivedEventArgs> const& handler);
        void FrameArrived(winrt::event_token const& token) noexcept;
        winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Kinect::AudioBeamFrame> AcquireLatestBeamFrames();
        bool IsPaused();
        void IsPaused(bool value);
        winrt::Windows::Kinect::AudioSource AudioSource();

    private:
        winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Kinect::AudioBeamFrame> m_latestBeamFrames;
        bool m_isPaused = false;
		winrt::Windows::Kinect::AudioSource m_audioSource;
    };

    struct AudioBeamFrameReference : AudioBeamFrameReferenceT<AudioBeamFrameReference>
    {
        AudioBeamFrameReference() = default;

        winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Kinect::AudioBeamFrame> AcquireBeamFrames();
        winrt::Windows::Foundation::TimeSpan RelativeTime();

    private:
        Foundation::Collections::IVectorView<Kinect::AudioBeamFrame> m_audioBeamFrames;
		winrt::Windows::Foundation::TimeSpan m_relativeTime;
    };

    struct AudioBeamSubFrame : AudioBeamSubFrameT<AudioBeamSubFrame>
    {
        AudioBeamSubFrame() = default;

        uint32_t FrameLengthInBytes();
        winrt::Windows::Foundation::TimeSpan Duration();
        float BeamAngle();
        float BeamAngleConfidence();
        winrt::Windows::Kinect::AudioBeamMode AudioBeamMode();
        winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Kinect::AudioBodyCorrelation> AudioBodyCorrelations();
        com_array<uint8_t> CopyFrameDataToArray();
        void CopyFrameDataToBuffer(winrt::Windows::Storage::Streams::IBuffer const& buffer);
        winrt::Windows::Storage::Streams::IBuffer LockAudioBuffer();
        winrt::Windows::Foundation::TimeSpan RelativeTime();

    private:
        winrt::Windows::Foundation::TimeSpan m_duration;
		float m_beamAngle;
        float m_beamAngleConfidence;
        winrt::Windows::Kinect::AudioBeamMode m_audioBeamMode;
        winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Kinect::AudioBodyCorrelation> m_audioBodyCorrelations;
        winrt::Windows::Storage::Streams::IBuffer m_lockAudioBuffer;
        winrt::Windows::Foundation::TimeSpan m_relativeTime;
    };

    struct AudioBodyCorrelation : AudioBodyCorrelationT<AudioBodyCorrelation>
    {
        AudioBodyCorrelation() = default;

        uint64_t BodyTrackingId();

    private:
        uint64_t m_bodyTrackingId = 0;
    };

    struct AudioSource : AudioSourceT<AudioSource>
    {
        AudioSource() = default;

        winrt::Windows::Kinect::KinectAudioCalibrationState AudioCalibrationState();
        winrt::event_token FrameCaptured(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::AudioSource, winrt::Windows::Kinect::FrameCapturedEventArgs> const& handler);
        void FrameCaptured(winrt::event_token const& token) noexcept;
        winrt::Windows::Kinect::KinectSensor KinectSensor();
        bool IsActive();
        uint32_t SubFrameLengthInBytes();
        winrt::Windows::Foundation::TimeSpan SubFrameDuration();
        uint32_t MaxSubFrameCount();
        winrt::Windows::Kinect::AudioBeamFrameReader OpenReader();
        winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Kinect::AudioBeam> AudioBeams();

    private:
        winrt::Windows::Kinect::KinectSensor m_kinectSensor;
        bool m_isActive;
		uint32_t m_subFrameLengthInBytes;
        winrt::Windows::Kinect::KinectAudioCalibrationState m_kinectAudioCalibrationState;
        winrt::Windows::Foundation::TimeSpan m_subFrameDuration;
        uint32_t m_maxSubFrameCount;
        winrt::Windows::Kinect::AudioBeamFrameReader m_audioBeamReader;
        winrt::Windows::Foundation::Collections::IVectorView<winrt::Windows::Kinect::AudioBeam> m_audioBeams;
    };

    struct ColorCameraSettings : ColorCameraSettingsT<ColorCameraSettings>
    {
        ColorCameraSettings() = default;
        ColorCameraSettings(::IColorCameraSettings *pColorCameraSettings) : m_pColorCameraSettings(pColorCameraSettings) {}

        winrt::Windows::Foundation::TimeSpan ExposureTime();
        winrt::Windows::Foundation::TimeSpan FrameInterval();
        float Gain();
        float Gamma();

    private:
        winrt::Windows::Foundation::TimeSpan m_exposureTime;
		winrt::Windows::Foundation::TimeSpan m_frameInterval;
        ::IColorCameraSettings *m_pColorCameraSettings = nullptr;

        float m_gain;
		float m_gamma;
    };

    struct ColorFrame : ColorFrameT<ColorFrame>
    {
        ColorFrame() = default;
        ColorFrame(::IColorFrame *pColorFrame) : m_pColorFrame(pColorFrame) {}

        winrt::Windows::Kinect::ColorImageFormat RawColorImageFormat();
        winrt::Windows::Kinect::FrameDescription FrameDescription();
        com_array<uint8_t> CopyRawFrameDataToArray();
        void CopyRawFrameDataToBuffer(winrt::Windows::Storage::Streams::IBuffer const& buffer);
        winrt::Windows::Storage::Streams::IBuffer LockRawImageBuffer();
        com_array<uint8_t> CopyConvertedFrameDataToArray(winrt::Windows::Kinect::ColorImageFormat const& colorFormat);
        void CopyConvertedFrameDataToBuffer(winrt::Windows::Storage::Streams::Buffer const& buffer, winrt::Windows::Kinect::ColorImageFormat const& colorFormat);
        winrt::Windows::Kinect::FrameDescription CreateFrameDescription(winrt::Windows::Kinect::ColorImageFormat const& format);
        winrt::Windows::Kinect::ColorCameraSettings ColorCameraSettings();
        winrt::Windows::Foundation::TimeSpan RelativeTime();
        winrt::Windows::Kinect::ColorFrameSource ColorFrameSource();

    private:
        ::IColorFrame *m_pColorFrame = nullptr;
        ColorImageFormat m_rawColorImageFormat = ColorImageFormat::Rgba;
        winrt::Windows::Storage::Streams::IBuffer m_rawImageBuffer;
        winrt::Windows::Foundation::TimeSpan m_relativeTime;
    };

    struct ColorFrameArrivedEventArgs : ColorFrameArrivedEventArgsT<ColorFrameArrivedEventArgs>
    {
        ColorFrameArrivedEventArgs() = default;

        winrt::Windows::Kinect::ColorFrameReference FrameReference();

    private:
        winrt::Windows::Kinect::ColorFrameReference m_frameReference;
    };

    struct ColorFrameReader : ColorFrameReaderT<ColorFrameReader>
    {
        ColorFrameReader() = default;
        ColorFrameReader(::IColorFrameReader *pColorFrameReader) : m_pColorFrameReader(pColorFrameReader) {}

        winrt::event_token FrameArrived(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::ColorFrameReader, winrt::Windows::Kinect::ColorFrameArrivedEventArgs> const& handler);
        void FrameArrived(winrt::event_token const& token) noexcept;
        winrt::Windows::Kinect::ColorFrame AcquireLatestFrame();
        bool IsPaused();
        void IsPaused(bool value);
        winrt::Windows::Kinect::ColorFrameSource ColorFrameSource();

    private:
        ::IColorFrameReader *m_pColorFrameReader = nullptr;
        bool m_isPaused = false;
        winrt::event<winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::ColorFrameReader, winrt::Windows::Kinect::ColorFrameArrivedEventArgs>> e_ColorFrameArrived;
    };

    struct ColorFrameReference : ColorFrameReferenceT<ColorFrameReference>
    {
        ColorFrameReference() = default;

        winrt::Windows::Kinect::ColorFrame AcquireFrame();
        winrt::Windows::Foundation::TimeSpan RelativeTime();
    };

    struct ColorFrameSource : ColorFrameSourceT<ColorFrameSource>
    {
        ColorFrameSource(::IColorFrameSource *pColorFrameSource) : m_pColorFrameSource(pColorFrameSource) {}

        winrt::event_token FrameCaptured(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::ColorFrameSource, winrt::Windows::Kinect::FrameCapturedEventArgs> const& handler);
        void FrameCaptured(winrt::event_token const& token) noexcept;
        bool IsActive();
        winrt::Windows::Kinect::ColorFrameReader OpenReader();
        winrt::Windows::Kinect::FrameDescription CreateFrameDescription(winrt::Windows::Kinect::ColorImageFormat const& format);
        winrt::Windows::Kinect::FrameDescription FrameDescription();
        winrt::Windows::Kinect::KinectSensor KinectSensor();

        private:
        ::IColorFrameSource *m_pColorFrameSource = nullptr;
    };

    struct DepthFrame : DepthFrameT<DepthFrame>
    {
        DepthFrame() = default;

        com_array<uint16_t> CopyFrameDataToArray();
        void CopyFrameDataToBuffer(winrt::Windows::Storage::Streams::IBuffer const& buffer);
        winrt::Windows::Storage::Streams::IBuffer LockImageBuffer();
        winrt::Windows::Kinect::FrameDescription FrameDescription();
        winrt::Windows::Foundation::TimeSpan RelativeTime();
        winrt::Windows::Kinect::DepthFrameSource DepthFrameSource();
        uint16_t DepthMinReliableDistance();
        uint16_t DepthMaxReliableDistance();

    private:
        uint16_t m_depthMinReliableDistance = 0;
		uint16_t m_depthMaxReliableDistance = 0;

        winrt::Windows::Storage::Streams::IBuffer m_lockImageBuffer;
        winrt::Windows::Kinect::FrameDescription m_frameDescription;
        winrt::Windows::Foundation::TimeSpan m_relativeTime;
        winrt::Windows::Kinect::DepthFrameSource m_pDepthFrameSource;
    };

    struct DepthFrameArrivedEventArgs : DepthFrameArrivedEventArgsT<DepthFrameArrivedEventArgs>
    {
        DepthFrameArrivedEventArgs() = default;

        winrt::Windows::Kinect::DepthFrameReference FrameReference();

    private:
        winrt::Windows::Kinect::DepthFrameReference m_frameReference;
    };

    struct DepthFrameReader : DepthFrameReaderT<DepthFrameReader>
    {
        DepthFrameReader() = default;
        DepthFrameReader(::IDepthFrameReader *pDepthFrameReader) : m_pDepthFrameReader(pDepthFrameReader) {}

        winrt::event_token FrameArrived(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::DepthFrameReader, winrt::Windows::Kinect::DepthFrameArrivedEventArgs> const& handler);
        void FrameArrived(winrt::event_token const& token) noexcept;
        winrt::Windows::Kinect::DepthFrame AcquireLatestFrame();
        bool IsPaused();
        void IsPaused(bool value);
        winrt::Windows::Kinect::DepthFrameSource DepthFrameSource();

    private:
        bool m_isPaused = false;
        ::IDepthFrameReader *m_pDepthFrameReader = nullptr;
    };

    struct DepthFrameReference : DepthFrameReferenceT<DepthFrameReference>
    {
        DepthFrameReference() = default;

        winrt::Windows::Kinect::DepthFrame AcquireFrame();
        winrt::Windows::Foundation::TimeSpan RelativeTime();
    };

    struct DepthFrameSource : DepthFrameSourceT<DepthFrameSource>
    {
        DepthFrameSource() = default;
        DepthFrameSource(::IDepthFrameSource *pDepthFrameSource) : m_pDepthFrameSource(pDepthFrameSource) {}

        winrt::event_token FrameCaptured(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::DepthFrameSource, winrt::Windows::Kinect::FrameCapturedEventArgs> const& handler);
        void FrameCaptured(winrt::event_token const& token) noexcept;
        bool IsActive();
        winrt::Windows::Kinect::DepthFrameReader OpenReader();
        uint16_t DepthMinReliableDistance();
        uint16_t DepthMaxReliableDistance();
        winrt::Windows::Kinect::FrameDescription FrameDescription();
        winrt::Windows::Kinect::KinectSensor KinectSensor();

    private:
        ::IDepthFrameSource *m_pDepthFrameSource = nullptr;
    };

    struct InfraredFrame : InfraredFrameT<InfraredFrame>
    {
        InfraredFrame() = default;

        com_array<uint16_t> CopyFrameDataToArray();
        void CopyFrameDataToBuffer(winrt::Windows::Storage::Streams::IBuffer const& buffer);
        winrt::Windows::Storage::Streams::IBuffer LockImageBuffer();
        winrt::Windows::Kinect::FrameDescription FrameDescription();
        winrt::Windows::Foundation::TimeSpan RelativeTime();
        winrt::Windows::Kinect::InfraredFrameSource InfraredFrameSource();
    };

    struct InfraredFrameArrivedEventArgs : InfraredFrameArrivedEventArgsT<InfraredFrameArrivedEventArgs>
    {
        InfraredFrameArrivedEventArgs() = default;

        winrt::Windows::Kinect::InfraredFrameReference FrameReference();
    };

    struct InfraredFrameReader : InfraredFrameReaderT<InfraredFrameReader>
    {
        InfraredFrameReader() = default;
        InfraredFrameReader(::IInfraredFrameReader *pInfraredFrameReader) : m_pInfraredFrameReader(pInfraredFrameReader) {}

        winrt::event_token FrameArrived(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::InfraredFrameReader, winrt::Windows::Kinect::InfraredFrameArrivedEventArgs> const& handler);
        void FrameArrived(winrt::event_token const& token) noexcept;
        winrt::Windows::Kinect::InfraredFrame AcquireLatestFrame();
        bool IsPaused();
        void IsPaused(bool value);
        winrt::Windows::Kinect::InfraredFrameSource InfraredFrameSource();

    private:
        ::IInfraredFrameReader *m_pInfraredFrameReader = nullptr;
    };

    struct InfraredFrameReference : InfraredFrameReferenceT<InfraredFrameReference>
    {
        InfraredFrameReference() = default;

        winrt::Windows::Kinect::InfraredFrame AcquireFrame();
        winrt::Windows::Foundation::TimeSpan RelativeTime();
    };

    struct InfraredFrameSource : InfraredFrameSourceT<InfraredFrameSource>
    {
        InfraredFrameSource() = default;
        InfraredFrameSource(::IInfraredFrameSource *pInfraredFrameSource) : m_pInfraredFrameSource(pInfraredFrameSource) {}

        winrt::event_token FrameCaptured(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::InfraredFrameSource, winrt::Windows::Kinect::FrameCapturedEventArgs> const& handler);
        void FrameCaptured(winrt::event_token const& token) noexcept;
        bool IsActive();
        winrt::Windows::Kinect::InfraredFrameReader OpenReader();
        winrt::Windows::Kinect::FrameDescription FrameDescription();
        winrt::Windows::Kinect::KinectSensor KinectSensor();

    private:
        ::IInfraredFrameSource *m_pInfraredFrameSource = nullptr;
    };

    struct LongExposureInfraredFrame : LongExposureInfraredFrameT<LongExposureInfraredFrame>
    {
        LongExposureInfraredFrame() = default;

        com_array<uint16_t> CopyFrameDataToArray();
        void CopyFrameDataToBuffer(winrt::Windows::Storage::Streams::IBuffer const& buffer);
        winrt::Windows::Storage::Streams::IBuffer LockImageBuffer();
        winrt::Windows::Kinect::FrameDescription FrameDescription();
        winrt::Windows::Foundation::TimeSpan RelativeTime();
        winrt::Windows::Kinect::LongExposureInfraredFrameSource LongExposureInfraredFrameSource();
    };

    struct LongExposureInfraredFrameArrivedEventArgs : LongExposureInfraredFrameArrivedEventArgsT<LongExposureInfraredFrameArrivedEventArgs>
    {
        LongExposureInfraredFrameArrivedEventArgs() = default;

        winrt::Windows::Kinect::LongExposureInfraredFrameReference FrameReference();
    };

    struct LongExposureInfraredFrameReader : LongExposureInfraredFrameReaderT<LongExposureInfraredFrameReader>
    {
        LongExposureInfraredFrameReader() = default;

        winrt::event_token FrameArrived(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::LongExposureInfraredFrameReader, winrt::Windows::Kinect::LongExposureInfraredFrameArrivedEventArgs> const& handler);
        void FrameArrived(winrt::event_token const& token) noexcept;
        winrt::Windows::Kinect::LongExposureInfraredFrame AcquireLatestFrame();
        bool IsPaused();
        void IsPaused(bool value);
        winrt::Windows::Kinect::LongExposureInfraredFrameSource LongExposureInfraredFrameSource();
    };

    struct LongExposureInfraredFrameReference : LongExposureInfraredFrameReferenceT<LongExposureInfraredFrameReference>
    {
        LongExposureInfraredFrameReference() = default;

        winrt::Windows::Kinect::LongExposureInfraredFrame AcquireFrame();
        winrt::Windows::Foundation::TimeSpan RelativeTime();
    };

    struct LongExposureInfraredFrameSource : LongExposureInfraredFrameSourceT<LongExposureInfraredFrameSource>
    {
        LongExposureInfraredFrameSource() = default;

        winrt::event_token FrameCaptured(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::LongExposureInfraredFrameSource, winrt::Windows::Kinect::FrameCapturedEventArgs> const& handler);
        void FrameCaptured(winrt::event_token const& token) noexcept;
        bool IsActive();
        winrt::Windows::Kinect::LongExposureInfraredFrameReader OpenReader();
        winrt::Windows::Kinect::FrameDescription FrameDescription();
        winrt::Windows::Kinect::KinectSensor KinectSensor();

    private:
        winrt::Windows::Kinect::KinectSensor m_kinectSensor;
    };

    struct MultiSourceFrame : MultiSourceFrameT<MultiSourceFrame>
    {
        MultiSourceFrame() = default;

        winrt::Windows::Kinect::ColorFrameReference ColorFrameReference();
        winrt::Windows::Kinect::DepthFrameReference DepthFrameReference();
        winrt::Windows::Kinect::BodyFrameReference BodyFrameReference();
        winrt::Windows::Kinect::BodyIndexFrameReference BodyIndexFrameReference();
        winrt::Windows::Kinect::InfraredFrameReference InfraredFrameReference();
        winrt::Windows::Kinect::LongExposureInfraredFrameReference LongExposureInfraredFrameReference();
    };

    struct MultiSourceFrameArrivedEventArgs : MultiSourceFrameArrivedEventArgsT<MultiSourceFrameArrivedEventArgs>
    {
        MultiSourceFrameArrivedEventArgs() = default;

        winrt::Windows::Kinect::MultiSourceFrameReference FrameReference();
    };

    struct MultiSourceFrameReader : MultiSourceFrameReaderT<MultiSourceFrameReader>
    {
        MultiSourceFrameReader() = default;

        winrt::event_token MultiSourceFrameArrived(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::MultiSourceFrameReader, winrt::Windows::Kinect::MultiSourceFrameArrivedEventArgs> const& handler);
        void MultiSourceFrameArrived(winrt::event_token const& token) noexcept;
        winrt::Windows::Kinect::MultiSourceFrame AcquireLatestFrame();
        winrt::Windows::Kinect::FrameSourceTypes FrameSourceTypes();
        bool IsPaused();
        void IsPaused(bool value);
        winrt::Windows::Kinect::KinectSensor KinectSensor();

    private:
        bool m_isPaused = false;
    };

    struct MultiSourceFrameReference : MultiSourceFrameReferenceT<MultiSourceFrameReference>
    {
        MultiSourceFrameReference() = default;

        winrt::Windows::Kinect::MultiSourceFrame AcquireFrame();
    };

    struct CoordinateMapper : CoordinateMapperT<CoordinateMapper>
    {
        CoordinateMapper() = default;

        winrt::Windows::Kinect::CameraIntrinsics GetDepthCameraIntrinsics();
        winrt::event_token CoordinateMappingChanged(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::CoordinateMapper, winrt::Windows::Kinect::CoordinateMappingChangedEventArgs> const& handler);
        void CoordinateMappingChanged(winrt::event_token const& token) noexcept;
        winrt::Windows::Kinect::DepthSpacePoint MapCameraPointToDepthSpace(winrt::Windows::Kinect::CameraSpacePoint const& cameraPoint);
        winrt::Windows::Kinect::ColorSpacePoint MapCameraPointToColorSpace(winrt::Windows::Kinect::CameraSpacePoint const& cameraPoint);
        winrt::Windows::Kinect::CameraSpacePoint MapDepthPointToCameraSpace(winrt::Windows::Kinect::DepthSpacePoint const& depthPoint, uint16_t depth);
        winrt::Windows::Kinect::ColorSpacePoint MapDepthPointToColorSpace(winrt::Windows::Kinect::DepthSpacePoint const& depthPoint, uint16_t depth);
        com_array<winrt::Windows::Kinect::DepthSpacePoint> MapCameraPointsToDepthSpace(array_view<winrt::Windows::Kinect::CameraSpacePoint const> cameraPoints);
        com_array<winrt::Windows::Kinect::ColorSpacePoint> MapCameraPointsToColorSpace(array_view<winrt::Windows::Kinect::CameraSpacePoint const> cameraPoints);
        com_array<winrt::Windows::Kinect::CameraSpacePoint> MapDepthPointsToCameraSpace(array_view<winrt::Windows::Kinect::DepthSpacePoint const> depthPoints, array_view<uint16_t const> depths);
        com_array<winrt::Windows::Kinect::ColorSpacePoint> MapDepthPointsToColorSpace(array_view<winrt::Windows::Kinect::DepthSpacePoint const> depthPoints, array_view<uint16_t const> depths);
        com_array<winrt::Windows::Kinect::CameraSpacePoint> MapDepthFrameToCameraSpace(array_view<uint16_t const> depthFrameData);
        com_array<winrt::Windows::Kinect::ColorSpacePoint> MapDepthFrameToColorSpace(array_view<uint16_t const> depthFrameData);
        com_array<winrt::Windows::Kinect::CameraSpacePoint> MapDepthFrameToCameraSpaceUsingIBuffer(winrt::Windows::Storage::Streams::IBuffer const& depthFrameData);
        com_array<winrt::Windows::Kinect::ColorSpacePoint> MapDepthFrameToColorSpaceUsingIBuffer(winrt::Windows::Storage::Streams::IBuffer const& depthFrameData);
        com_array<winrt::Windows::Kinect::DepthSpacePoint> MapColorFrameToDepthSpace(array_view<uint16_t const> depthFrameData);
        com_array<winrt::Windows::Kinect::CameraSpacePoint> MapColorFrameToCameraSpace(array_view<uint16_t const> depthFrameData);
        com_array<winrt::Windows::Kinect::DepthSpacePoint> MapColorFrameToDepthSpaceUsingIBuffer(winrt::Windows::Storage::Streams::IBuffer const& depthFrameData);
        com_array<winrt::Windows::Kinect::CameraSpacePoint> MapColorFrameToCameraSpaceUsingIBuffer(winrt::Windows::Storage::Streams::IBuffer const& depthFrameData);
        com_array<winrt::Windows::Foundation::Point> GetDepthFrameToCameraSpaceTable();
    };

    struct CoordinateMappingChangedEventArgs : CoordinateMappingChangedEventArgsT<CoordinateMappingChangedEventArgs>
    {
        CoordinateMappingChangedEventArgs() = default;
    };

    struct IsAvailableChangedEventArgs : IsAvailableChangedEventArgsT<IsAvailableChangedEventArgs>
    {
        IsAvailableChangedEventArgs() = default;

        bool IsAvailable();

    private:
        bool m_isAvailable = false;
    };

    struct FrameCapturedEventArgs : FrameCapturedEventArgsT<FrameCapturedEventArgs>
    {
        FrameCapturedEventArgs() = default;

        winrt::Windows::Kinect::FrameSourceTypes FrameType();
        winrt::Windows::Kinect::FrameCapturedStatus FrameStatus();
        winrt::Windows::Foundation::TimeSpan RelativeTime();
    };

    struct FrameDescription : FrameDescriptionT<FrameDescription>
    {
        FrameDescription(::IFrameDescription *pFrameDescription) : m_pFrameDescription(pFrameDescription) {}

        int32_t Width();
        int32_t Height();
        float HorizontalFieldOfView();
        float VerticalFieldOfView();
        float DiagonalFieldOfView();
        uint32_t LengthInPixels();
        uint32_t BytesPerPixel();

        private:
        ::IFrameDescription *m_pFrameDescription = nullptr;
    };

    struct KinectSensor : KinectSensorT<KinectSensor>
    {
        KinectSensor()
        {
            GetDefaultKinectSensor(&m_pKinectSensor);
        }

        static winrt::Windows::Kinect::KinectSensor GetDefault();
        static winrt::Windows::Foundation::Collections::IObservableMap<hstring, winrt::Windows::Kinect::KinectSensor> Sensors();
        winrt::event_token IsAvailableChanged(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Kinect::KinectSensor, winrt::Windows::Kinect::IsAvailableChangedEventArgs> const& handler);
        void IsAvailableChanged(winrt::event_token const& token) noexcept;
        void Open();
        void Close();
        bool IsOpen();
        bool IsAvailable();
        winrt::Windows::Kinect::ColorFrameSource ColorFrameSource();
        winrt::Windows::Kinect::DepthFrameSource DepthFrameSource();
        winrt::Windows::Kinect::BodyFrameSource BodyFrameSource();
        winrt::Windows::Kinect::BodyIndexFrameSource BodyIndexFrameSource();
        winrt::Windows::Kinect::InfraredFrameSource InfraredFrameSource();
        winrt::Windows::Kinect::LongExposureInfraredFrameSource LongExposureInfraredFrameSource();
        winrt::Windows::Kinect::AudioSource AudioSource();
        winrt::Windows::Kinect::MultiSourceFrameReader OpenMultiSourceFrameReader(winrt::Windows::Kinect::FrameSourceTypes const& enabledFrameSourceTypes);
        winrt::Windows::Kinect::CoordinateMapper CoordinateMapper();
        hstring UniqueKinectId();
        winrt::Windows::Kinect::KinectCapabilities KinectCapabilities();

        private:
        ::IKinectSensor *m_pKinectSensor = nullptr;
    };
}
namespace winrt::Windows::Kinect::factory_implementation
{
    struct KinectSensor : KinectSensorT<KinectSensor, implementation::KinectSensor>
    {
    };
}
