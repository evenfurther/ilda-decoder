compare_output = find_program('compare-output.sh')

test('check dump',
     compare_output,
     args: [ilda_dump, files('growing_circle.dump'), files('growing_circle.ild')],
     env: ['STRICT_MODE=1'])

test('check liveness 12k',
     compare_output,
     args: [ilda_check_liveness, files('growing_circle.live12k'), files('growing_circle.ild'), '12k'],
     env: ['STRICT_MODE=1'])

test('check liveness 30k',
     compare_output,
     args: [ilda_check_liveness, files('growing_circle.live30k'), files('growing_circle.ild'), '30k'],
     env: ['STRICT_MODE=1'])

test('max records',
     compare_output,
     args: [ilda_max_records, files('growing_circle.records'), files('growing_circle.ild')],
     env: ['STRICT_MODE=1'])

chunked_dump = executable('chunked-dump', '../ilda-dump.c',
                          c_args: ['-DILDA_TEST_SHORT_READS'],
                          link_with: ilda_decoder_lib)
test('dump with short reads',
     compare_output,
     args: [chunked_dump, files('growing_circle.dump'), files('growing_circle.ild')])

strict_total_frames = executable('strict-total-frames', 'strict-total-frames.c',
                                 include_directories: include_directories('..'),
                                 link_with: ilda_decoder_lib)
test('strict total frames', strict_total_frames)
