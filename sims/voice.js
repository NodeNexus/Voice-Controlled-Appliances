// voice_parser.h, line for line: whole words only, and single letters as buttons.
const ALL = -1, UNKNOWN = -2;
const WORDS = { light: 0, lights: 0, lamp: 0, one: 0, 1: 0, fan: 1, two: 1, 2: 1, tv: 2, television: 2, three: 2, 3: 2, socket: 3, plug: 3, four: 3, 4: 3, all: ALL, everything: ALL };

/** Returns [device, on]. device is 0-3, -1 for all of them, or -2 when the phrase was not understood. */
export function parseVoice(text) {
  const words = text.match(/[a-z0-9]+/gi) || [];
  if (words.join('').length === 1) {
    const letter = words[0], index = 'ABCD'.indexOf(letter.toUpperCase());
    if (index >= 0) return [index, letter === letter.toUpperCase()];
  }
  let device = UNKNOWN, on = null;
  for (const word of words.map((w) => w.toLowerCase())) {
    if (word === 'on') on = true;
    else if (word === 'off') on = false;
    if (Object.hasOwn(WORDS, word)) device = WORDS[word];
  }
  return device === UNKNOWN || on === null ? [UNKNOWN, false] : [device, on];
}

export default {
  note: 'On the real thing you say this to your phone. Try an ordinary sentence too: nothing should switch.',
  controls: [{ type: 'text', id: 'say', label: 'Say something', value: 'turn on the light', button: 'Send', examples: ['turn on the light', 'fan on', 'television on please', 'turn everything off', 'what a nice day', 'B'] }],
  create: () => ({ relays: [false, false, false, false], log: [] }),
  act: {
    say(s, c, text) {
      const phrase = text.trim();
      if (!phrase) return;
      const [device, on] = parseVoice(phrase);
      if (device === UNKNOWN) { s.log.push(`> ${phrase}`, 'Try: light on, fan off, all off'); return; }
      s.relays = s.relays.map((now, i) => (device === ALL || device === i ? on : now));
      s.log.push(`> ${phrase}`, on ? 'Switched on' : 'Switched off');
    },
  },
  mount(stage, { serial, el }, s) {
    const names = ['Light', 'Fan', 'TV', 'Socket'];
    const tiles = names.map((name) => el('li', {}, el('i'), el('span', {}, name), el('b', {}, 'off')));
    stage.append(el('ul', { className: 'appliances' }, ...tiles));
    const print = serial(stage, { title: 'Bluetooth, as your phone shows it' });
    return () => {
      tiles.forEach((tile, i) => { tile.className = s.relays[i] ? 'on' : ''; tile.lastChild.textContent = s.relays[i] ? 'on' : 'off'; });
      while (s.log.length) print(s.log.shift());
    };
  },
};
