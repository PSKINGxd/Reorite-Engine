/*
PS VIBE CODED NOTICE
This Code is Vibe Coded
because the Developer dosen't
know how to code for Video
or Audio System

Thank You <3
*/

#pragma once

#include <SDL2/SDL.h>

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cerrno>

// FFmpeg Headers
extern "C" {
    #include <libavformat/avformat.h>
    #include <libavcodec/avcodec.h>
    #include <libavutil/avutil.h>
    #include <libswscale/swscale.h>
}

#include "src/helper.hpp"

namespace ReoriteVN {

    class Video {
    private:

        // FFmpeg: Video file information
        AVFormatContext* format = nullptr;

        // FFmpeg: Video decoder
        AVCodecContext* codec = nullptr;

        // FFmpeg: Video stream
        AVStream* stream = nullptr;

        // FFmpeg: Decoded frame and packet
        AVFrame* frame = nullptr;
        AVPacket* packet = nullptr;

        // FFmpeg: Pixel format converter
        SwsContext* scaler = nullptr;

        // SDL: Texture used to display video
        SDL_Texture* texture = nullptr;

        // Video stream index
        int videoStream = -1;

        // Video dimensions
        int width = 0;
        int height = 0;

        // Playback states
        bool loaded = false;
        bool playing = false;
        bool frameReady = false;

        // End-of-file handling
        bool demuxEOF = false;
        bool flushSent = false;

        // Becomes true only when FFmpeg confirms that no decoded frames remain.
        bool finished = false;

        // Video timing
        double clockSeconds = 0.0;
        double frameTime = 0.0;
        double fallbackTime = 0.0;
        double frameDuration = 1.0 / 30.0;

        // First frame timestamp
        int64_t firstPTS = AV_NOPTS_VALUE;

        // SDL performance counter
        Uint64 lastCounter = 0;

        // RGBA pixel buffer
        std::vector<uint8_t> pixels;

        // Last error message
        std::string error;

        // Convert FFmpeg error code into readable text
        std::string FFmpegError(int code) {
            char buffer[AV_ERROR_MAX_STRING_SIZE];

            av_strerror(code, buffer, sizeof(buffer));

            return std::string(buffer);
        }

        // Store an error and return false
        bool Fail(const std::string& message) {
            error = message;
            std::cerr << "[Reorite Video] " << error << std::endl;

            return false;
        }

        // Decode the next available video frame
        bool DecodeNextFrame() {

            while (true) {

                // First, check whether the decoder already has a frame
                int result = avcodec_receive_frame(codec, frame);

                if (result == 0) {

                    // Get the presentation timestamp
                    int64_t pts = frame->best_effort_timestamp;

                    // Calculate the frame's playback time
                    if (pts != AV_NOPTS_VALUE) {

                        if (firstPTS == AV_NOPTS_VALUE)
                            firstPTS = pts;

                        frameTime =
                            (pts - firstPTS) *
                            av_q2d(stream->time_base);

                        fallbackTime = frameTime + frameDuration;
                    }
                    else {
                        // Some video formats may not provide timestamps
                        frameTime = fallbackTime;
                        fallbackTime += frameDuration;
                    }

                    frameReady = true;
                    return true;
                }

                // Decoder has finished processing the stream.
                // At this point FFmpeg has no more frames to return.
                if (result == AVERROR_EOF) {
                    finished = true;
                    return false;
                }

                // Decoder needs another packet
                if (result != AVERROR(EAGAIN))
                    return Fail("Frame decoding failed: " + FFmpegError(result));

                // If the file has ended, send the decoder its final packet
                if (demuxEOF) {

                    if (!flushSent) {

                        result = avcodec_send_packet(codec, nullptr);

                        if (result < 0 && result != AVERROR_EOF)
                            return Fail("Decoder flush failed: " + FFmpegError(result));

                        flushSent = true;
                        continue;
                    }

                    return false;
                }

                // Read the next packet from the media file
                result = av_read_frame(format, packet);

                if (result < 0) {
                    demuxEOF = true;
                    continue;
                }

                // Only send packets belonging to the video stream
                if (packet->stream_index == videoStream) {

                    result = avcodec_send_packet(codec, packet);

                    av_packet_unref(packet);

                    if (result < 0)
                        return Fail("Packet submission failed: " + FFmpegError(result));
                }
                else {
                    // Ignore audio and other streams for now
                    av_packet_unref(packet);
                }
            }
        }

        // Convert the decoded frame into RGBA pixels
        bool ConvertFrame() {

            scaler = sws_getCachedContext(
                scaler,
                width,
                height,
                static_cast<AVPixelFormat>(frame->format),
                width,
                height,
                AV_PIX_FMT_RGBA,
                SWS_BILINEAR,
                nullptr,
                nullptr,
                nullptr
            );

            if (!scaler)
                return Fail("Could not create FFmpeg pixel converter.");

            uint8_t* destination[4] = {
                pixels.data(), nullptr, nullptr, nullptr
            };

            int linesize[4] = {
                width * 4, 0, 0, 0
            };

            // Convert the frame from its original format to RGBA
            int result = sws_scale(
                scaler,
                frame->data,
                frame->linesize,
                0,
                height,
                destination,
                linesize
            );

            if (result <= 0)
                return Fail("Pixel conversion failed.");

            // Upload converted pixels to the SDL texture
            if (SDL_UpdateTexture(
                texture,
                nullptr,
                pixels.data(),
                width * 4
            ) != 0) {
                return Fail(SDL_GetError());
            }

            return true;
        }

    public:

        // Open a video file
        bool Load(const char* path, bool autoplay = false) {

            Unload();
            error.clear();

            if (!path)
                return Fail("Video path is null.");

            if (!renderer)
                return Fail("SDL Renderer is not initialized.");

            // Open the media file
            int result = avformat_open_input(
                &format,
                path,
                nullptr,
                nullptr
            );

            if (result < 0)
                return Fail("Cannot open video: " + FFmpegError(result));

            // Read stream information
            result = avformat_find_stream_info(format, nullptr);

            if (result < 0)
                return Fail("Cannot read video information: " + FFmpegError(result));

            // Find the first video stream
            for (unsigned int i = 0; i < format->nb_streams; i++) {

                if (format->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
                    videoStream = static_cast<int>(i);
                    break;
                }
            }

            if (videoStream < 0)
                return Fail("No video stream found.");

            stream = format->streams[videoStream];

            // Find the decoder for this video format
            const AVCodec* decoder = avcodec_find_decoder(
                stream->codecpar->codec_id
            );

            if (!decoder)
                return Fail("Video decoder not found.");

            // Allocate decoder context
            codec = avcodec_alloc_context3(decoder);

            if (!codec)
                return Fail("Could not allocate decoder.");

            // Copy stream parameters into decoder
            result = avcodec_parameters_to_context(
                codec,
                stream->codecpar
            );

            if (result < 0)
                return Fail("Could not configure decoder.");

            // Initialize decoder
            result = avcodec_open2(codec, decoder, nullptr);

            if (result < 0)
                return Fail("Could not open decoder: " + FFmpegError(result));

            // Store video dimensions
            width = codec->width;
            height = codec->height;

            if (width <= 0 || height <= 0)
                return Fail("Invalid video dimensions.");

            // Allocate frame and packet
            frame = av_frame_alloc();
            packet = av_packet_alloc();

            if (!frame || !packet)
                return Fail("Could not allocate FFmpeg frame or packet.");

            // Calculate frame duration from the stream frame rate
            AVRational fps = stream->avg_frame_rate;

            if (fps.num > 0 && fps.den > 0) {
                double rate = av_q2d(fps);

                if (rate > 0.0)
                    frameDuration = 1.0 / rate;
            }

            // Allocate memory for RGBA pixels
            pixels.resize(static_cast<size_t>(width) * height * 4);

            // Create SDL texture for video rendering
            texture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA32,
                SDL_TEXTUREACCESS_STREAMING,
                width,
                height
            );

            if (!texture)
                return Fail(SDL_GetError());

            loaded = true;

            // Start playback if requested
            if (autoplay)
                Play();

            std::cout << "[Reorite Video] Loaded: "
                      << path << std::endl;

            return true;
        }

        // Start or resume playback
        void Play() {

            if (!loaded || playing)
                return;

            lastCounter = SDL_GetPerformanceCounter();
            playing = true;
        }

        // Pause playback
        void Pause() {
            playing = false;
        }

        // Update video frames (call inside the main loop)
        void Update() {

            if (!loaded || !playing)
                return;

            // Calculate elapsed time since the previous update
            Uint64 currentCounter = SDL_GetPerformanceCounter();

            double delta =
                static_cast<double>(currentCounter - lastCounter) /
                static_cast<double>(SDL_GetPerformanceFrequency());

            lastCounter = currentCounter;

            clockSeconds += delta;

            // Decode a frame if we do not already have one waiting
            if (!frameReady) {

                if (!DecodeNextFrame()) {
                    playing = false;
                    return;
                }
            }

            // Wait until the frame's presentation time
            if (frameTime > clockSeconds)
                return;

            // Convert and upload the frame
            if (!ConvertFrame()) {
                playing = false;
                return;
            }

            frameReady = false;
        }

        // Draw video on the SDL renderer
        void Render(int x = 0, int y = 0, int w = 0, int h = 0) {

            if (!loaded || !texture || !renderer)
                return;

            // Use original video dimensions if no size is provided
            if (w <= 0) w = width;
            if (h <= 0) h = height;

            SDL_Rect destination = {
                x, y, w, h
            };

            SDL_RenderCopy(
                renderer,
                texture,
                nullptr,
                &destination
            );
        }

        // Check whether the video is currently playing
        bool IsPlaying() const {
            return playing;
        }

        // Check whether decoding reached the actual end of the video.
        // This remains false if playback stopped because of a decoding error.
        bool IsFinished() const {
            return finished;
        }

        // Check whether a video is loaded
        bool IsLoaded() const {
            return loaded;
        }

        // Get video dimensions
        int GetWidth() const {
            return width;
        }

        int GetHeight() const {
            return height;
        }

        // Get the last error
        const std::string& GetError() const {
            return error;
        }

        // Release all video resources
        void Unload() {

            playing = false;
            loaded = false;
            frameReady = false;

            // Release SDL texture
            if (texture) {
                SDL_DestroyTexture(texture);
                texture = nullptr;
            }

            // Release FFmpeg resources
            if (scaler) {
                sws_freeContext(scaler);
                scaler = nullptr;
            }

            if (packet) {
                av_packet_free(&packet);
            }

            if (frame) {
                av_frame_free(&frame);
            }

            if (codec) {
                avcodec_free_context(&codec);
            }

            if (format) {
                avformat_close_input(&format);
            }

            // Reset playback information
            stream = nullptr;
            videoStream = -1;

            width = 0;
            height = 0;

            clockSeconds = 0.0;
            frameTime = 0.0;
            fallbackTime = 0.0;

            firstPTS = AV_NOPTS_VALUE;

            demuxEOF = false;
            flushSent = false;
            finished = false;

            pixels.clear();
        }

        // Automatically release resources when object is destroyed
        ~Video() {
            Unload();
        }
    };

}
