# Red Alert 2 Serial Number Generator

A repository designed to help legitimate users who have lost their Red Alert 2 CD keys.

**Try the live demo:** https://archeychen.github.io/Ra2Keygen/

## Disclaimer

**This algorithm is sourced from the internet and this project is intended for research and educational purposes only.**

Having a CD key does **NOT** allow you to play Red Alert 2 directly. Players still require an original game disc to pass SafeDisc authentication. This project is designed solely to help legitimate users who have lost the CD key printed on their original game packaging.

**Please do not abuse this tool.** Support the developers by purchasing legitimate copies of the game.

## Files

- `ra2_keygen.c` - Command-line version of the serial generator
- `ra2_keygen.html` - Web-based version with interactive interface

## Usage

### C Version
```bash
gcc -o ra2_keygen ra2_keygen.c
./ra2_keygen                              # Generate RA2 and YR serials
./ra2_keygen 123456-789012-345678         # Calculate checksum for custom input
./ra2_keygen --debug-prefix=1234          # Generate with custom prefix
```

### Web Version
Open `ra2_keygen.html` in any modern web browser. No server required.

## Algorithm

The algorithm generates valid Red Alert 2 serial numbers using:
- 18-digit base numbers with specific prefixes (025 for RA2, 050 for YR)
- Dual checksum calculation (mod 97 and mod 93)
- Format: `XXXXXX-XXXXXX-XXXXXX-####`

## License

This project is provided **AS IS** without warranty of any kind, express or implied, including but not limited to the warranties of merchantability, fitness for a particular purpose and noninfringement. In no event shall the authors or copyright holders be liable for any claim, damages or other liability, whether in an action of contract, tort or otherwise, arising from, out of or in connection with the software or the use or other dealings in the software.
