# Movement Controlled Expression Pedal

![Movement Controlled Expression Pedal](photo.jpg)

Also known as the Dance-to-Wah Adaptor. An HC-SR04 ultrasonic distance sensor moves the expression pedal on a Zoom G1Xon. The Arduino dims an LED with PWM, smoothed by about 200 uF of capacitance, and the LED shines on a light dependent resistor wired across the pedal's pot. The pedal still works normally otherwise.

## Hardware

Arduino Uno, Pro Mini, Pro Micro or Leonardo.

## Code

- [`UltrasonicExpressionPedal/UltrasonicExpressionPedal.ino`](UltrasonicExpressionPedal/UltrasonicExpressionPedal.ino)

## Write-Up

Photos, video and the full story are on [woz.lol](https://woz.lol/ultrasonic-expression-pedal-build-guide/).

## License

MIT, see [LICENSE](LICENSE).
