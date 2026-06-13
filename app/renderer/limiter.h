#pragma once
class frame_limiter
{
public:
    explicit frame_limiter( int targetFPS )
    {
        timeBeginPeriod( 1 );

        LARGE_INTEGER f;
        QueryPerformanceFrequency( &f );
        freq = double( f.QuadPart );
        targetTicks = freq / targetFPS;

        QueryPerformanceCounter( &f );
        last = double( f.QuadPart );
    }

    ~frame_limiter( )
    {
        timeEndPeriod( 1 );
    }

    void limit( )
    {
        LARGE_INTEGER li;
        QueryPerformanceCounter( &li );
        double now = double( li.QuadPart );

        double elapsed = now - last;
        if (elapsed < targetTicks) {
            double remaining = targetTicks - elapsed;

            if (remaining > freq * 0.002) { 
                Sleep( DWORD( ( remaining / freq ) * 1000.0 ) - 1 );
            }

            do {
                QueryPerformanceCounter( &li );
                now = double( li.QuadPart );
            } while (now - last < targetTicks);
        }

        last = now;
    }

    void setFPS( int fps )
    {
        targetTicks = freq / fps;
    }

private:
    double freq {};
    double targetTicks {};
    double last {};
};
