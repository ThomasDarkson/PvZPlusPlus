package;

import openfl.display.DisplayObjectShader;

class SharpnessShader extends DisplayObjectShader
{
    @:glFragmentSource('
        #pragma header

        uniform float strength;
        uniform float cloudyWeather;
        uniform float weatherModal;
        uniform float weatherTime;
        uniform float weatherPhaseTime;
        float cloudHash(vec2 p)
        {
            return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
        }
        float cloudSilhouette(vec2 p)
        {
            float d = length((p - vec2(-0.45, 0.10)) / vec2(0.62, 0.50)) - 1.0;
            d = min(d, length((p - vec2(0.00, -0.18)) / vec2(0.66, 0.65)) - 1.0);
            d = min(d, length((p - vec2(0.58, 0.05)) / vec2(0.57, 0.48)) - 1.0);
            d = min(d, length((p - vec2(0.08, 0.29)) / vec2(0.84, 0.34)) - 1.0);
            return 1.0 - smoothstep(-0.04, 0.16, d);
        }
        float fallingRain(vec2 uv, float layer)
        {
            vec2 scale = mix(vec2(82.0, 22.0), vec2(113.0, 30.0), layer);
            float wind = sin(weatherTime * 0.45 + layer * 2.0) * 0.7 + weatherTime * 0.25;
            vec2 p = uv * scale;
            p.x += uv.y * 7.0 + wind + layer * 13.7;
            p.y -= weatherTime * mix(10.0, 14.0, layer);
            vec2 cell = floor(p);
            float seed = cloudHash(cell + vec2(layer * 31.0, 5.0));
            vec2 center = vec2(0.2 + cloudHash(cell + vec2(17.0, layer)) * 0.6,
                0.35 + cloudHash(cell + vec2(3.0, layer + 29.0)) * 0.3);
            vec2 local = fract(p) - center;
            float tilt = (seed - 0.5) * 0.16 + sin(weatherTime * 0.4) * 0.08;
            float width = mix(0.09, 0.18, seed);
            float length = mix(0.20, 0.40, cloudHash(cell + vec2(43.0, layer)));
            float streak = (1.0 - smoothstep(width * 0.35, width, abs(local.x + local.y * tilt))) *
                (1.0 - smoothstep(length * 0.65, length, abs(local.y)));
            return streak * mix(0.45, 1.0, seed) * step(0.65, cloudHash(cell + vec2(71.0, layer + 13.0)));
        }

        void main(void)
        {
            float radius = max(1.0, openfl_TextureSize.x / 1280.0);
            vec2 texel = radius / openfl_TextureSize;
            vec2 halfPixel = 0.5 / openfl_TextureSize;
            vec2 low = halfPixel;
            vec2 high = vec2(1.0) - low;
            vec2 uv = clamp(openfl_TextureCoordv, low, high);
            vec4 center = texture2D(openfl_Texture, uv);
            vec3 north = texture2D(openfl_Texture, clamp(uv + vec2(0.0, -texel.y), low, high)).rgb;
            vec3 south = texture2D(openfl_Texture, clamp(uv + vec2(0.0, texel.y), low, high)).rgb;
            vec3 west = texture2D(openfl_Texture, clamp(uv + vec2(-texel.x, 0.0), low, high)).rgb;
            vec3 east = texture2D(openfl_Texture, clamp(uv + vec2(texel.x, 0.0), low, high)).rgb;
            vec3 average = (north + south + west + east) * 0.25;
            vec3 detail = clamp(center.rgb - average, vec3(-0.20), vec3(0.20));
            vec3 minimum = min(center.rgb, min(min(north, south), min(west, east)));
            vec3 maximum = max(center.rgb, max(max(north, south), max(west, east)));
            vec3 allowance = (maximum - minimum) * (0.08 * strength);
            vec3 sharpened = clamp(center.rgb + (3.0 * strength) * detail,
                max(vec3(0.0), minimum - allowance), min(vec3(1.0), maximum + allowance));
            if (cloudyWeather > 0.5)
            {
                float heavy = 1.0 - step(0.5, abs(cloudyWeather - 2.0));
                float warning = 1.0 - step(0.5, abs(cloudyWeather - 3.0));
                float returning = 1.0 - step(0.5, abs(cloudyWeather - 4.0));
                float ending = 1.0 - step(0.5, abs(cloudyWeather - 5.0));
                float sweep = warning * clamp(weatherPhaseTime / 1.2, 0.0, 1.0);
                float returnProgress = clamp(weatherPhaseTime / 2.0, 0.0, 1.0);
                float cloudClock = weatherTime - warning * weatherPhaseTime;
                float shadow = 0.0;
                for (int cloud = 0; cloud < 9; cloud++)
                {
                    float id = float(cloud);
                    vec2 seed = vec2(cloudHash(vec2(id, 2.0)), cloudHash(vec2(id, 11.0)));
                    float x = mod(seed.x * 1.8 - cloudClock * (0.013 + seed.y * 0.007), 1.8) - 0.4;
                    x -= sweep * 1.8;
                    x += returning * (1.0 - returnProgress) * 1.8;
                    float y = 0.25 + seed.y * 0.66;
                    vec2 size = vec2(0.115 + seed.y * 0.05, 0.10 + seed.x * 0.055);
                    shadow = max(shadow, cloudSilhouette((uv - vec2(x, y)) / size));
                }
                shadow *= (1.0 - max(heavy, ending));
                shadow *= mix(1.0, returnProgress, returning);
                float rainAmount = max(heavy * smoothstep(0.0, 1.5, weatherPhaseTime),
                    max(returning * (1.0 - clamp(weatherPhaseTime, 0.0, 1.0)),
                        ending * (1.0 - smoothstep(0.0, 1.0, weatherPhaseTime))));
                rainAmount *= 1.0 - step(0.5, weatherModal);
                float lawn = smoothstep(0.16, 0.19, uv.y);
                float seedBank = (1.0 - smoothstep(0.215, 0.225, uv.y)) * step(0.16, uv.x);
                float menuButton = step(0.87, uv.x) * (1.0 - step(0.19, uv.y));
                float progressMeter = step(0.68, uv.x) * step(0.91, uv.y);
                lawn *= (1.0 - max(seedBank, max(menuButton, progressMeter)));
                vec3 overcast = sharpened * (0.98 + ending * 0.02 - shadow * 0.40);
                float rain = max(fallingRain(uv, 0.0), fallingRain(uv, 1.0) * 0.7);
                rain *= 1.0 - step(0.5, weatherModal);
                sharpened = mix(sharpened, overcast, lawn);
                sharpened *= 1.0 - rainAmount * 0.29;
                sharpened = mix(sharpened, vec3(dot(sharpened, vec3(0.299, 0.587, 0.114))), rainAmount * 0.14);
                sharpened += vec3(0.30, 0.36, 0.41) * rain * rainAmount;
            }
            gl_FragColor = vec4(sharpened, center.a) * openfl_Alphav;
        }
    ')
    public function new()
    {
        super();
        strength.value = [0.0];
        cloudyWeather.value = [0.0];
        weatherTime.value = [0.0];
        weatherPhaseTime.value = [0.0];
    }
}
