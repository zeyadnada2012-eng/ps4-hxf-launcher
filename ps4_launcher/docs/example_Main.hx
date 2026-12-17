package;

import flixel.FlxGame;
import flixel.FlxState;
import openfl.display.Sprite;
import openfl.Lib;
import lime.system.System;
import lime.app.Application;

#if ps4
import cpp.Lib;
#end

class Main extends Sprite
{
    public function new()
    {
        super();

        // Initialize PS4-specific systems early
        #if ps4
        PS4Init.init();
        #end

        // Create FlxGame with PS4-optimized settings
        var game = new FlxGame(
            0, 0,                    // Use full screen resolution
            PlayState,               // Initial state
            1,                       // Zoom level
            60,                      // Target FPS
            60,                      // Max accumulation
            false,                   // VSync (handled by PS4)
            false                    // Show FPS
        );

        addChild(game);
    }

    #if ps4
    // PS4-specific initialization
    class PS4Init
    {
        public static function init():Void
        {
            // Initialize PS4 modules
            System.init({
                companyName: "MyStudio",
                productName: "My HaxeFlixel Game",
                version: "1.0.0"
            });

            // Set up debug logging
            Debug.init();

            // Configure for PS4 hardware
            Application.current.window.setFullscreen(true);
            Application.current.window.setVSyncEnabled(true);
        }
    }

    // Debug logging for PS4
    class Debug
    {
        @:native("debugNetInit") public static extern function init(host:String, port:Int, level:Int):Int;
        @:native("debugNetPrintf") public static extern function log(level:Int, message:String):Void;
        @:native("debugNetFinish") public static extern function finish():Void;

        public static function init():Void
        {
            // Get host IP from environment or use default
            var host = System.getEnv("DEBUG_HOST") ?? "192.168.1.100";
            var port = Std.parseInt(System.getEnv("DEBUG_PORT") ?? "18194");
            init(host, port, 1);
            log(1, "[Game] PS4 Debug initialized");
        }

        public static function log(message:String):Void
        {
            log(1, message);
        }

        public static function error(message:String):Void
        {
            log(3, "[ERROR] " + message);
        }

        public static function warn(message:String):Void
        {
            log(2, "[WARN] " + message);
        }
    }
    #end
}

// Example PlayState with PS4 controller support
class PlayState extends FlxState
{
    override public function create():Void
    {
        super.create();

        #if ps4
        // PS4-specific setup
        setupPS4Controls();
        #end

        // Your game initialization here
        var text = new flixel.text.FlxText(0, 0, FlxG.width, "Hello PS4 HaxeFlixel!", 32);
        text.screenCenter();
        add(text);
    }

    #if ps4
    function setupPS4Controls():Void
    {
        // FlxG.gamepads should work with orbisPad backend
        // Map PS4 buttons
        FlxG.gamepads.mapping = {
            up: FlxGamepad.UP,
            down: FlxGamepad.DOWN,
            left: FlxGamepad.LEFT,
            right: FlxGamepad.RIGHT,
            a: FlxGamepad.A,      // Cross
            b: FlxGamepad.B,      // Circle
            x: FlxGamepad.X,      // Square
            y: FlxGamepad.Y,      // Triangle
            start: FlxGamepad.START,    // Options
            back: FlxGamepad.BACK,      // Touchpad/PS
            leftTrigger: FlxGamepad.LEFT_TRIGGER,
            rightTrigger: FlxGamepad.RIGHT_TRIGGER,
            leftShoulder: FlxGamepad.LEFT_SHOULDER,  // L1
            rightShoulder: FlxGamepad.RIGHT_SHOULDER // R1
        };
    }
    #end

    override public function update(elapsed:Float):Void
    {
        super.update(elapsed);

        #if ps4
        // PS4-specific update logic
        if (FlxG.keys.justPressed.ESCAPE || FlxG.gamepads.justPressed.START)
        {
            // Options button pressed - pause menu
            FlxG.switchState(new PauseState());
        }
        #end
    }

    override public function destroy():Void
    {
        super.destroy();
    }
}

// Simple pause state
class PauseState extends FlxState
{
    override public function create():Void
    {
        super.create();

        var bg = new flixel.FlxSprite(0, 0);
        bg.makeGraphic(FlxG.width, FlxG.height, 0x80000000);
        add(bg);

        var text = new flixel.text.FlxText(0, 0, FlxG.width, "PAUSED\n\nPress OPTIONS to resume", 48);
        text.alignment = "center";
        text.screenCenter();
        add(text);
    }

    override public function update(elapsed:Float):Void
    {
        super.update(elapsed);

        if (FlxG.keys.justPressed.ESCAPE || FlxG.gamepads.justPressed.START)
        {
            FlxG.switchState(new PlayState());
        }
    }
}