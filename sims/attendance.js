// RFID-Attendance.ino: cards sign in and out, the same card is ignored for 5 s.
const REPEAT_MS = 5000, MESSAGE_MS = 2500;
const PEOPLE = { '73488A2B': 'Asha', '1F04C7D9': 'Ravi' };

export default {
  speed: 1,
  note: 'Tap the same card again after five seconds to sign out.',
  controls: [{ type: 'buttons', id: 'tap', label: 'Tap a card', items: [['73488A2B', 'Card of Asha'], ['1F04C7D9', 'Card of Ravi'], ['8BE2305C', 'Unknown card']] }],
  create: () => ({ inside: {}, last: '', lastScan: -1e9, messageAt: null, top: 'Scan your card', bottom: '0 signed in', log: ['uptime_s,uid,name,event'], now: 0 }),
  step(s, c, dt, now) {
    s.now = now;
    if (s.messageAt !== null && now - s.messageAt >= MESSAGE_MS) {
      s.messageAt = null;
      s.top = 'Scan your card';
      s.bottom = `${Object.values(s.inside).filter(Boolean).length} signed in`;
    }
  },
  act: {
    tap(s, c, uid, now) {
      const repeat = uid === s.last && now - s.lastScan < REPEAT_MS;
      s.lastScan = now;
      if (repeat) return;
      s.last = uid;
      const name = PEOPLE[uid];
      if (name) s.inside[uid] = !s.inside[uid];
      s.top = name || 'Unknown card';
      s.bottom = name ? (s.inside[uid] ? 'Signed in' : 'Signed out') : uid;
      s.log.push([Math.floor(now / 1000), uid, name || '', name ? (s.inside[uid] ? 'in' : 'out') : 'unknown'].join(','));
      s.messageAt = now;
    },
  },
  mount(stage, { lcd, serial }, s) {
    const show = lcd(stage), print = serial(stage);
    return () => {
      show(s.top, s.bottom);
      while (s.log.length) print(s.log.shift());
    };
  },
};
