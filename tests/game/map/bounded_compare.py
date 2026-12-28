"""Compare native policies against a *completed* original-only recording."""
from bounded_record import borrow, publish
from bounded_strings import (Buffer, PROMPT, check_equal, observe_write, observed_pokes,
                             require, service, state, visible)
from fixture_gate import TYPED
from semantic_cases import Fixture, ptr


class Bounded(Fixture):
    def __init__(self, row, image, case, recording, sources, certificate):
        self.meta = recording['meta']
        super().__init__(row, image, case, recording['events'], self.meta['span'], certificate)
        self.sources = sources
        self.buffers = {}
        self.observed = []

    def external(self, memory, where):
        seg, off = where
        require(seg in (self.cs, self.ds), 'unknown external owner')
        name = ('code' if seg == self.cs else 'data', off)
        data = self.sources[name]
        start = ptr(seg, off)
        require(memory[start:start+len(data)] == data, 'input changed', name)
        return Buffer(name, len(data), lambda n: bytes(memory[start:start+n]))

    def string(self, offset):
        def get(n):
            if self.name == '0D6D' and offset == 43 and offset not in self.buffers:
                return bytes([self.local['menu']])
            return self.buffers[offset][:n]
        return borrow(self.name, self.sizes, self.buffers, offset, get)

    def write_string(self, write):
        if write is None:
            return None
        dst, data, changes = write
        # Preserve the old prefix during append. Do not fill unprovided tail
        # bytes, infer old length or copy any bytes from the reference trace.
        result = bytearray(self.buffers.get(dst, b''))
        for start, chunk in changes:
            require(start <= len(result) and start+len(chunk) <= self.sizes[dst],
                    'unbounded provider output', dst)
            result[start:start+len(chunk)] = chunk
        publish(self.buffers, dst, bytes(result[:len(data)]))
        if self.name == '0D6D' and dst == 43:
            self.local['menu'] = result[0]
        return observe_write(write, lambda d, i, n: self.buffers[d][i:i+n])

    def event(self, tag, *args):
        require(not self.halted and self.n < len(self.events), 'extra service', self.n+1)
        want = self.events[self.n]
        self.n += 1
        key = self.meta['id']
        require(tag == want['tag'], key, self.n, 'service order', hex(tag), hex(want['tag']))
        stopped = self.n == self.case['stop']
        parts, write = service(tag, args, self.caps, stopped)
        def nested():
            return visible(self.name, tag, lambda d: self.updated(self.fields-d))
        got = dict(tag=tag, ordinal=self.n, args=parts, before=state(self.m, self.span),
                   nested=nested(), stopped=stopped)
        check_equal(got, {k: want[k] for k in got}, key, self.n)
        if stopped:
            self.halted = True
        else:
            self.updates()
            output = self.write_string(write)
            reply = want['reply']
            # Only the named value supplied by this script is available.
            for k in ('answer', 'nonnull', 'equal'):
                if hasattr(self, k):
                    delattr(self, k)
            for k, value in reply.items():
                require(k in ('answer', 'nonnull', 'equal'), 'unknown scripted reply')
                setattr(self, k, value)
            got.update(reply=reply, output=output, after=state(self.m, self.span),
                       writes=observed_pokes(self.case, self.n, self.updated), updated=nested())
        check_equal(got, want, key, self.n)
        self.observed.append(got)
        return not stopped


def compare(sample, record, lib):
    meta, row, image, _, case, src, cert = sample
    require(record['meta'] == meta, 'different input or ordering')
    fixture = Bounded(row, image, case, record, src, cert)
    try:
        result = TYPED[fixture.name](fixture, lib)
        if fixture.error:
            raise fixture.error
        require(fixture.n == meta['calls'] and fixture.halted == bool(meta['stop']),
                meta['id'], 'completion or refusal')
        exposed = [visible(fixture.name, tag, lambda d: fixture.updated(fixture.fields-d))
                   for tag in (PROMPT, 0x08020716) if any(e['tag'] == tag for e in fixture.observed)]
        actual = dict(meta=meta, events=fixture.observed, final=state(fixture.m, fixture.span), exposed=exposed,
                      result=None if fixture.halted else result)
        check_equal(actual, record, meta['id'], 'return')
        return actual
    except Exception as exc:
        exc.add_note(f"{meta['id']}: processed {fixture.n} calls, refusal={fixture.halted}")
        raise
    finally:
        fixture.keep.clear()
