/*
PS VIBE CODE NOTICE
- This file is vibe coded
  cause creator forgot
  how to make splash screen
*/


#pragma once

#include <SDL2/SDL.h>

#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <cmath>

// FFmpeg Headers
extern "C" {
    #include <libavformat/avformat.h>
    #include <libavcodec/avcodec.h>
    #include <libavutil/avutil.h>
    #include <libswscale/swscale.h>
}

#include "src/helper.hpp"

// Reorite Engine Splash Screen
namespace Reorite::Splash {

    // Video displayed during Engine startup.
    inline const char* VideoPath = Reorite::System::SplashVideoPath;

    // Play the splash video using the Engine's existing SDL Renderer.
    static inline bool Show() {

        if (!Reorite::System::SplashScreen)
            return true;

        // -------------------------------------------------
        // FFmpeg Resources
        // -------------------------------------------------

        AVFormatContext* format = nullptr;
        AVCodecContext* codec = nullptr;

        AVStream* stream = nullptr;

        AVFrame* frame = nullptr;
        AVPacket* packet = nullptr;

        SwsContext* scaler = nullptr;

        SDL_Texture* texture = nullptr;

        int videoStream = -1;

        int videoWidth = 0;
        int videoHeight = 0;

        std::vector<uint8_t> pixels;

        // -------------------------------------------------
        // Playback State
        // -------------------------------------------------

        bool playbackOK = true;
        bool decoderEOF = false;
        bool demuxEOF = false;
        bool flushSent = false;

        bool frameReady = false;

        double clockSeconds = 0.0;
        double frameTime = 0.0;
        double fallbackTime = 0.0;

        double frameDuration = 1.0 / 30.0;
        double finalDisplayUntil = 0.0;

        int64_t firstPTS = AV_NOPTS_VALUE;

        Uint64 startCounter = 0;

        // -------------------------------------------------
        // FFmpeg Error Helper
        // -------------------------------------------------

        auto FFmpegError = [](int code) -> std::string {

            char buffer[AV_ERROR_MAX_STRING_SIZE];

            av_strerror(code, buffer, sizeof(buffer));

            return std::string(buffer);
        };

        // -------------------------------------------------
        // Error Handler
        // -------------------------------------------------

        auto Fail = [&](const std::string& message) {

            std::cerr << "[Reorite Splash] "
                      << message << std::endl;

            playbackOK = false;
        };

        // -------------------------------------------------
        // Resource Cleanup
        // -------------------------------------------------

        auto Cleanup = [&]() {

            // SDL Texture
            if (texture) {
                SDL_DestroyTexture(texture);
                texture = nullptr;
            }

            // FFmpeg Resources
            if (scaler) {
                sws_freeContext(scaler);
                scaler = nullptr;
            }

            if (packet)
                av_packet_free(&packet);

            if (frame)
                av_frame_free(&frame);

            if (codec)
                avcodec_free_context(&codec);

            if (format)
                avformat_close_input(&format);

            pixels.clear();
        };

        // -------------------------------------------------
        // Main Initialization & Playback
        // -------------------------------------------------

        do {

            // Check SDL Renderer
            if (!renderer) {
                Fail("SDL Renderer is not initialized.");
                break;
            }

            // Check Video Path
            if (!VideoPath) {
                Fail("Splash video path is null.");
                break;
            }

            // -------------------------------------------------
            // 1. Open Video File
            // -------------------------------------------------

            int result = avformat_open_input(
                &format,
                VideoPath,
                nullptr,
                nullptr
            );

            if (result < 0) {
                Fail("Cannot open video: " + FFmpegError(result));
                break;
            }

            // Read Video Information
            result = avformat_find_stream_info(format, nullptr);

            if (result < 0) {
                Fail("Cannot read video information: " + FFmpegError(result));
                break;
            }

            // -------------------------------------------------
            // 2. Find Video Stream
            // -------------------------------------------------

            const AVCodec* decoder = nullptr;

            videoStream = av_find_best_stream(
                format,
                AVMEDIA_TYPE_VIDEO,
                -1,
                -1,
                &decoder,
                0
            );

            if (videoStream < 0 || !decoder) {
                Fail("No supported video stream found.");
                break;
            }

            stream = format->streams[videoStream];

            // -------------------------------------------------
            // 3. Initialize Video Decoder
            // -------------------------------------------------

            codec = avcodec_alloc_context3(decoder);

            if (!codec) {
                Fail("Could not allocate decoder context.");
                break;
            }

            result = avcodec_parameters_to_context(
                codec,
                stream->codecpar
            );

            if (result < 0) {
                Fail("Could not configure decoder.");
                break;
            }

            result = avcodec_open2(codec, decoder, nullptr);

            if (result < 0) {
                Fail("Could not open decoder: " + FFmpegError(result));
                break;
            }

            // Video Dimensions
            videoWidth = codec->width;
            videoHeight = codec->height;

            if (videoWidth <= 0 || videoHeight <= 0) {
                Fail("Invalid video dimensions.");
                break;
            }

            // -------------------------------------------------
            // 4. Allocate Frame & Packet
            // -------------------------------------------------

            frame = av_frame_alloc();
            packet = av_packet_alloc();

            if (!frame || !packet) {
                Fail("Could not allocate FFmpeg frame or packet.");
                break;
            }

            // -------------------------------------------------
            // 5. Calculate Frame Duration
            // -------------------------------------------------

            AVRational fps = stream->avg_frame_rate;

            if (fps.num <= 0 || fps.den <= 0)
                fps = stream->r_frame_rate;

            if (fps.num > 0 && fps.den > 0) {

                double rate = av_q2d(fps);

                if (rate > 0.0)
                    frameDuration = 1.0 / rate;
            }

            // -------------------------------------------------
            // 6. Allocate RGBA Pixel Buffer
            // -------------------------------------------------

            pixels.resize(
                static_cast<size_t>(videoWidth) *
                static_cast<size_t>(videoHeight) * 4
            );

            // -------------------------------------------------
            // 7. Create SDL Texture
            // -------------------------------------------------

            texture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA32,
                SDL_TEXTUREACCESS_STREAMING,
                videoWidth,
                videoHeight
            );

            if (!texture) {
                Fail(SDL_GetError());
                break;
            }

            // -------------------------------------------------
            // 8. Decode Next Video Frame
            // -------------------------------------------------

            auto DecodeNextFrame = [&]() -> bool {

                while (true) {

                    // Ask decoder for an available frame.
                    result = avcodec_receive_frame(codec, frame);

                    if (result == 0) {

                        int64_t pts = frame->best_effort_timestamp;

                        // Calculate presentation time.
                        if (pts != AV_NOPTS_VALUE) {

                            if (firstPTS == AV_NOPTS_VALUE)
                                firstPTS = pts;

                            frameTime =
                                (pts - firstPTS) *
                                av_q2d(stream->time_base);

                        }
                        else {

                            // Fallback when timestamps are unavailable.
                            frameTime = fallbackTime;
                        }

                        fallbackTime = frameTime + frameDuration;

                        frameReady = true;

                        return true;
                    }

                    // Decoder has no more frames.
                    if (result == AVERROR_EOF) {

                        decoderEOF = true;

                        return false;
                    }

                    // Unexpected decoding error.
                    if (result != AVERROR(EAGAIN)) {

                        Fail(
                            "Frame decoding failed: " +
                            FFmpegError(result)
                        );

                        return false;
                    }

                    // -------------------------------------------------
                    // Flush decoder after reaching file EOF.
                    // -------------------------------------------------

                    if (demuxEOF) {

                        if (!flushSent) {

                            result = avcodec_send_packet(codec, nullptr);

                            if (result < 0 && result != AVERROR_EOF) {

                                Fail(
                                    "Decoder flush failed: " +
                                    FFmpegError(result)
                                );

                                return false;
                            }

                            flushSent = true;

                            continue;
                        }

                        // Prevent an infinite loop if decoder stalls.
                        Fail("Decoder stopped unexpectedly after flushing.");

                        return false;
                    }

                    // -------------------------------------------------
                    // Read Next Packet
                    // -------------------------------------------------

                    result = av_read_frame(format, packet);

                    if (result == AVERROR_EOF) {

                        demuxEOF = true;

                        continue;
                    }

                    if (result < 0) {

                        Fail(
                            "Could not read video packet: " +
                            FFmpegError(result)
                        );

                        return false;
                    }

                    // Only process video packets.
                    if (packet->stream_index == videoStream) {

                        result = avcodec_send_packet(codec, packet);

                        av_packet_unref(packet);

                        if (result < 0) {

                            Fail(
                                "Packet submission failed: " +
                                FFmpegError(result)
                            );

                            return false;
                        }

                    }
                    else {

                        // Ignore audio and other streams.
                        av_packet_unref(packet);
                    }
                }
            };

            // -------------------------------------------------
            // 9. Convert Frame into RGBA
            // -------------------------------------------------

            auto ConvertFrame = [&]() -> bool {

                scaler = sws_getCachedContext(
                    scaler,
                    videoWidth,
                    videoHeight,
                    static_cast<AVPixelFormat>(frame->format),
                    videoWidth,
                    videoHeight,
                    AV_PIX_FMT_RGBA,
                    SWS_BILINEAR,
                    nullptr,
                    nullptr,
                    nullptr
                );

                if (!scaler) {
                    Fail("Could not create pixel converter.");
                    return false;
                }

                uint8_t* destination[4] = {
                    pixels.data(),
                    nullptr,
                    nullptr,
                    nullptr
                };

                int linesize[4] = {
                    videoWidth * 4,
                    0,
                    0,
                    0
                };

                // Convert FFmpeg frame to RGBA.
                int converted = sws_scale(
                    scaler,
                    frame->data,
                    frame->linesize,
                    0,
                    videoHeight,
                    destination,
                    linesize
                );

                if (converted <= 0) {
                    Fail("Pixel conversion failed.");
                    return false;
                }

                // Upload pixels to SDL Texture.
                if (SDL_UpdateTexture(
                    texture,
                    nullptr,
                    pixels.data(),
                    videoWidth * 4
                ) != 0) {

                    Fail(SDL_GetError());

                    return false;
                }

                return true;
            };

            // -------------------------------------------------
            // 10. Start Video Playback
            // -------------------------------------------------

            if (!DecodeNextFrame()) {

                if (playbackOK)
                    Fail("Video contains no decodable frames.");

                break;
            }

            startCounter = SDL_GetPerformanceCounter();

            std::cout << "[Reorite Splash] Playing: "
                      << VideoPath << std::endl;

            // -------------------------------------------------
            // 11. Splash Playback Loop
            // -------------------------------------------------

            while (Reorite::Running()) {

                Reorite::Update();

                // Calculate elapsed playback time.
                Uint64 currentCounter = SDL_GetPerformanceCounter();

                clockSeconds =
                    static_cast<double>(currentCounter - startCounter) /
                    static_cast<double>(SDL_GetPerformanceFrequency());

                // Display a frame when its presentation time arrives.
                if (frameReady && clockSeconds >= frameTime) {

                    if (!ConvertFrame())
                        break;

                    frameReady = false;

                    // Prepare the next frame.
                    if (!DecodeNextFrame()) {

                        if (!playbackOK)
                            break;

                        // Keep the last frame visible briefly.
                        finalDisplayUntil = clockSeconds + frameDuration;
                    }
                }

                // All frames have been decoded and displayed.
                if (decoderEOF && clockSeconds >= finalDisplayUntil)
                    break;

                // Render current video texture.
                SDL_Rect destination = {
                    0,
                    0,
                    Reorite::Window::width,
                    Reorite::Window::height
                };

                if (SDL_RenderCopy(
                    renderer,
                    texture,
                    nullptr,
                    &destination
                ) != 0) {

                    Fail(SDL_GetError());

                    break;
                }

                Reorite::Render();
            }

        } while (false);

        // -------------------------------------------------
        // 12. Release All Resources
        // -------------------------------------------------

        bool completed = playbackOK && decoderEOF;

        Cleanup();

        if (completed)
            std::cout << "[Reorite Splash] Playback completed."
                      << std::endl;

        return completed;
    }
}
